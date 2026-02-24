const fs = require('fs');
const path = require('path');

let passed = 0;
let failed = 0;

function test(name, fn) {
  try {
    fn();
    console.log('✓ ' + name);
    passed++;
  } catch (e) {
    console.log('✗ ' + name + ': ' + e.message);
    failed++;
  }
}

function expect(value) {
  return {
    toBe: function(expected) {
      if (value !== expected) {
        throw new Error('Expected ' + value + ' to be ' + expected);
      }
    },
    toBeDefined: function() {
      if (value === undefined) {
        throw new Error('Expected value to be defined');
      }
    },
    toBeTrue: function() {
      if (value !== true) {
        throw new Error('Expected value to be true');
      }
    }
  };
}

// Test that package.json exists and has required fields
test('package.json exists', () => {
  const packagePath = path.join(__dirname, 'package.json');
  expect(fs.existsSync(packagePath)).toBeTrue();
});

test('package.json has valid name', () => {
  const pkg = require('./package.json');
  expect(pkg.name).toBe('anti-nap');
});

test('package.json has valid version', () => {
  const pkg = require('./package.json');
  expect(pkg.version).toBeDefined();
  expect(typeof pkg.version).toBe('string');
});

test('package.json has author', () => {
  const pkg = require('./package.json');
  expect(pkg.author).toBeDefined();
});

// Test that pebble configuration exists
test('package.json has pebble configuration', () => {
  const pkg = require('./package.json');
  expect(pkg.pebble).toBeDefined();
  expect(pkg.pebble.displayName).toBeDefined();
});

// Test that source files exist
test('src directory exists', () => {
  const srcPath = path.join(__dirname, 'src');
  expect(fs.existsSync(srcPath)).toBeTrue();
});

// Test that README exists
test('README.md exists', () => {
  const readmePath = path.join(__dirname, 'README.md');
  expect(fs.existsSync(readmePath)).toBeTrue();
});

console.log('\n' + passed + ' passed, ' + failed + ' failed');
process.exit(failed > 0 ? 1 : 0);
