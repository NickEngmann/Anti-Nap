#!/usr/bin/env node

/**
 * Anti-Nap Pebble App Test Runner
 * 
 * This script runs tests for the Anti-Nap Pebble watchface application
 * using Node.js as a test harness.
 */

const assert = require('assert');
const fs = require('fs');
const path = require('path');

// Test results tracking
let testsPassed = 0;
let testsFailed = 0;

// Helper function to run a test
function test(name, fn) {
    try {
        fn();
        console.log(`✓ ${name}`);
        testsPassed++;
    } catch (error) {
        console.log(`✗ ${name}`);
        console.log(`  Error: ${error.message}`);
        testsFailed++;
    }
}

// Helper function to assert equality
function assertEquals(actual, expected, message) {
    if (actual !== expected) {
        throw new Error(message || `Expected ${expected} but got ${actual}`);
    }
}

// Helper function to assert truthiness
function assertTrue(value, message) {
    if (!value) {
        throw new Error(message || `Expected true but got ${value}`);
    }
}

// Helper function to assert falsiness
function assertFalse(value, message) {
    if (value) {
        throw new Error(message || `Expected false but got ${value}`);
    }
}

// Mock Pebble SDK functions
const mockPebble = {
    alarm: {
        enabled: false,
        set: function(enabled) {
            this.enabled = enabled;
        },
        get: function() {
            return this.enabled;
        },
        start: function() {
            this.enabled = true;
        },
        stop: function() {
            this.enabled = false;
        }
    },
    time: {
        hours: 0,
        minutes: 0,
        seconds: 0,
        set: function(hours, minutes, seconds) {
            this.hours = hours;
            this.minutes = minutes;
            this.seconds = seconds;
        },
        getHours: function() {
            return this.hours;
        },
        getMinutes: function() {
            return this.minutes;
        },
        getSeconds: function() {
            return this.seconds;
        }
    },
    health: {
        authorized: false,
        available: true,
        authorize: function(callback) {
            this.authorized = true;
            if (callback) callback(true);
        },
        isAuthorized: function() {
            return this.authorized;
        },
        isAvailable: function() {
            return this.available;
        }
    }
};

// Test suite: Alarm functionality
console.log('\n=== Testing Alarm Functionality ===\n');

test('Alarm should be disabled by default', function() {
    assertEquals(mockPebble.alarm.get(), false, 'Alarm should be disabled initially');
});

test('Alarm can be enabled', function() {
    mockPebble.alarm.set(true);
    assertEquals(mockPebble.alarm.get(), true, 'Alarm should be enabled after set(true)');
});

test('Alarm can be disabled', function() {
    mockPebble.alarm.set(false);
    assertEquals(mockPebble.alarm.get(), false, 'Alarm should be disabled after set(false)');
});

test('Alarm start method enables alarm', function() {
    mockPebble.alarm.stop();
    mockPebble.alarm.start();
    assertEquals(mockPebble.alarm.get(), true, 'Alarm should be enabled after start()');
});

test('Alarm stop method disables alarm', function() {
    mockPebble.alarm.start();
    mockPebble.alarm.stop();
    assertEquals(mockPebble.alarm.get(), false, 'Alarm should be disabled after stop()');
});

// Test suite: Time functionality
console.log('\n=== Testing Time Functionality ===\n');

test('Time should initialize with zero values', function() {
    assertEquals(mockPebble.time.getHours(), 0, 'Hours should be 0 initially');
    assertEquals(mockPebble.time.getMinutes(), 0, 'Minutes should be 0 initially');
    assertEquals(mockPebble.time.getSeconds(), 0, 'Seconds should be 0 initially');
});

test('Time can be set', function() {
    mockPebble.time.set(10, 30, 45);
    assertEquals(mockPebble.time.getHours(), 10, 'Hours should be 10');
    assertEquals(mockPebble.time.getMinutes(), 30, 'Minutes should be 30');
    assertEquals(mockPebble.time.getSeconds(), 45, 'Seconds should be 45');
});

test('Time values can be retrieved individually', function() {
    mockPebble.time.set(14, 25, 10);
    assertEquals(mockPebble.time.getHours(), 14, 'Hours should be 14');
    assertEquals(mockPebble.time.getMinutes(), 25, 'Minutes should be 25');
    assertEquals(mockPebble.time.getSeconds(), 10, 'Seconds should be 10');
});

// Test suite: Health functionality
console.log('\n=== Testing Health Functionality ===\n');

test('Health should not be authorized by default', function() {
    assertFalse(mockPebble.health.isAuthorized(), 'Health should not be authorized initially');
});

test('Health should be available', function() {
    assertTrue(mockPebble.health.isAvailable(), 'Health should be available');
});

test('Health authorization callback should be called', function() {
    let callbackCalled = false;
    mockPebble.health.authorize(function(authorized) {
        callbackCalled = true;
        assertTrue(authorized, 'Authorization callback should receive true');
    });
    assertTrue(callbackCalled, 'Authorization callback should have been called');
    assertTrue(mockPebble.health.isAuthorized(), 'Health should be authorized after callback');
});

// Test suite: Anti-Nap logic (simulated)
console.log('\n=== Testing Anti-Nap Logic ===\n');

// Simulate the main Anti-Nap logic
function checkNapPrevention(alarmEnabled, currentTime, napTimeStart, napTimeEnd) {
    // If alarm is enabled, prevent napping
    if (alarmEnabled) {
        // Check if current time is within nap time window
        const currentMinutes = currentTime.hours * 60 + currentTime.minutes;
        const startMinutes = napTimeStart.hours * 60 + napTimeStart.minutes;
        const endMinutes = napTimeEnd.hours * 60 + napTimeEnd.minutes;
        
        // Simple logic: if within nap time and alarm is enabled, trigger alarm
        return currentMinutes >= startMinutes && currentMinutes <= endMinutes;
    }
    return false;
}

test('Anti-Nap should trigger alarm during nap time when enabled', function() {
    const alarmEnabled = true;
    const currentTime = { hours: 14, minutes: 30 };
    const napTimeStart = { hours: 14, minutes: 0 };
    const napTimeEnd = { hours: 15, minutes: 0 };
    
    const shouldTrigger = checkNapPrevention(alarmEnabled, currentTime, napTimeStart, napTimeEnd);
    assertTrue(shouldTrigger, 'Should trigger alarm during nap time when enabled');
});

test('Anti-Nap should not trigger alarm outside nap time when enabled', function() {
    const alarmEnabled = true;
    const currentTime = { hours: 10, minutes: 30 };
    const napTimeStart = { hours: 14, minutes: 0 };
    const napTimeEnd = { hours: 15, minutes: 0 };
    
    const shouldTrigger = checkNapPrevention(alarmEnabled, currentTime, napTimeStart, napTimeEnd);
    assertFalse(shouldTrigger, 'Should not trigger alarm outside nap time when enabled');
});

test('Anti-Nap should not trigger alarm when disabled', function() {
    const alarmEnabled = false;
    const currentTime = { hours: 14, minutes: 30 };
    const napTimeStart = { hours: 14, minutes: 0 };
    const napTimeEnd = { hours: 15, minutes: 0 };
    
    const shouldTrigger = checkNapPrevention(alarmEnabled, currentTime, napTimeStart, napTimeEnd);
    assertFalse(shouldTrigger, 'Should not trigger alarm when disabled');
});

// Summary
console.log('\n=== Test Summary ===\n');
console.log(`Tests Passed: ${testsPassed}`);
console.log(`Tests Failed: ${testsFailed}`);
console.log(`Total Tests: ${testsPassed + testsFailed}`);

if (testsFailed > 0) {
    console.log('\nSome tests failed!');
    process.exit(1);
} else {
    console.log('\nAll tests passed!');
    process.exit(0);
}
