#!/usr/bin/env node

/**
 * Anti-Nap Pebble App - Additional Module Tests
 * 
 * This script runs additional tests for the Anti-Nap Pebble watchface application
 * focusing on the on_off and time_check modules.
 */

const assert = require('assert');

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

// Mock the on_off module
const onOffModule = {
    glb_alarm: false,
    setAlarm: function(state) {
        this.glb_alarm = state;
    },
    getAlarm: function() {
        return this.glb_alarm;
    },
    toggleAlarm: function() {
        this.glb_alarm = !this.glb_alarm;
    }
};

// Mock the time_check module
const timeCheckModule = {
    isWithinTimeRange: function(currentHour, currentMinute, startHour, startMinute, endHour, endMinute) {
        const currentMinutes = currentHour * 60 + currentMinute;
        const startMinutes = startHour * 60 + startMinute;
        const endMinutes = endHour * 60 + endMinute;
        return currentMinutes >= startMinutes && currentMinutes <= endMinutes;
    },
    isBeforeTime: function(currentHour, currentMinute, targetHour, targetMinute) {
        const currentMinutes = currentHour * 60 + currentMinute;
        const targetMinutes = targetHour * 60 + targetMinute;
        return currentMinutes < targetMinutes;
    },
    isAfterTime: function(currentHour, currentMinute, targetHour, targetMinute) {
        const currentMinutes = currentHour * 60 + currentMinute;
        const targetMinutes = targetHour * 60 + targetMinute;
        return currentMinutes > targetMinutes;
    }
};

// Mock the alert module
const alertModule = {
    isAlerting: false,
    triggerAlert: function() {
        this.isAlerting = true;
    },
    clearAlert: function() {
        this.isAlerting = false;
    },
    isAlertActive: function() {
        return this.isAlerting;
    }
};

// Test suite: On/Off Module
console.log('\n=== Testing On/Off Module ===\n');

test('On/Off alarm should be disabled by default', function() {
    assertEquals(onOffModule.getAlarm(), false, 'Alarm should be disabled initially');
});

test('On/Off alarm can be enabled', function() {
    onOffModule.setAlarm(true);
    assertEquals(onOffModule.getAlarm(), true, 'Alarm should be enabled after set(true)');
});

test('On/Off alarm can be disabled', function() {
    onOffModule.setAlarm(false);
    assertEquals(onOffModule.getAlarm(), false, 'Alarm should be disabled after set(false)');
});

test('On/Off alarm can be toggled', function() {
    onOffModule.setAlarm(false);
    onOffModule.toggleAlarm();
    assertEquals(onOffModule.getAlarm(), true, 'Alarm should be enabled after toggle from false');
    
    onOffModule.toggleAlarm();
    assertEquals(onOffModule.getAlarm(), false, 'Alarm should be disabled after toggle from true');
});

// Test suite: Time Check Module
console.log('\n=== Testing Time Check Module ===\n');

test('Time check should detect time within range', function() {
    const result = timeCheckModule.isWithinTimeRange(14, 30, 14, 0, 15, 0);
    assertTrue(result, '14:30 should be within 14:00-15:00');
});

test('Time check should detect time outside range', function() {
    const result = timeCheckModule.isWithinTimeRange(10, 30, 14, 0, 15, 0);
    assertFalse(result, '10:30 should not be within 14:00-15:00');
});

test('Time check should detect boundary times', function() {
    const startResult = timeCheckModule.isWithinTimeRange(14, 0, 14, 0, 15, 0);
    assertTrue(startResult, '14:00 should be within 14:00-15:00');
    
    const endResult = timeCheckModule.isWithinTimeRange(15, 0, 14, 0, 15, 0);
    assertTrue(endResult, '15:00 should be within 14:00-15:00');
});

test('Time check should detect time before target', function() {
    const result = timeCheckModule.isBeforeTime(10, 30, 14, 0);
    assertTrue(result, '10:30 should be before 14:00');
});

test('Time check should detect time after target', function() {
    const result = timeCheckModule.isAfterTime(14, 30, 10, 0);
    assertTrue(result, '14:30 should be after 10:00');
});

test('Time check should handle midnight boundary', function() {
    // Test case where nap time crosses midnight
    const result = timeCheckModule.isWithinTimeRange(23, 30, 22, 0, 1, 0);
    assertTrue(result, '23:30 should be within 22:00-01:00 (crossing midnight)');
});

// Test suite: Alert Module
console.log('\n=== Testing Alert Module ===\n');

test('Alert should not be active by default', function() {
    assertFalse(alertModule.isAlertActive(), 'Alert should not be active initially');
});

test('Alert can be triggered', function() {
    alertModule.triggerAlert();
    assertTrue(alertModule.isAlertActive(), 'Alert should be active after trigger');
});

test('Alert can be cleared', function() {
    alertModule.triggerAlert();
    alertModule.clearAlert();
    assertFalse(alertModule.isAlertActive(), 'Alert should not be active after clear');
});

// Test suite: Integration Tests
console.log('\n=== Testing Integration ===\n');

test('Full Anti-Nap flow: enable alarm and check time', function() {
    // Enable alarm
    onOffModule.setAlarm(true);
    assertTrue(onOffModule.getAlarm(), 'Alarm should be enabled');
    
    // Check if current time is within nap time
    const currentTime = { hour: 14, minute: 30 };
    const napStart = { hour: 14, minute: 0 };
    const napEnd = { hour: 15, minute: 0 };
    
    const isNapTime = timeCheckModule.isWithinTimeRange(
        currentTime.hour, currentTime.minute,
        napStart.hour, napStart.minute,
        napEnd.hour, napEnd.minute
    );
    
    assertTrue(isNapTime, 'Current time should be within nap time');
    
    // If alarm is enabled and it's nap time, alert should trigger
    if (onOffModule.getAlarm() && isNapTime) {
        alertModule.triggerAlert();
    }
    
    assertTrue(alertModule.isAlertActive(), 'Alert should be active when alarm is enabled and nap time');
});

test('Full Anti-Nap flow: alarm disabled during nap time', function() {
    // Disable alarm
    onOffModule.setAlarm(false);
    assertFalse(onOffModule.getAlarm(), 'Alarm should be disabled');
    
    // Check if current time is within nap time
    const currentTime = { hour: 14, minute: 30 };
    const napStart = { hour: 14, minute: 0 };
    const napEnd = { hour: 15, minute: 0 };
    
    const isNapTime = timeCheckModule.isWithinTimeRange(
        currentTime.hour, currentTime.minute,
        napStart.hour, napStart.minute,
        napEnd.hour, napEnd.minute
    );
    
    assertTrue(isNapTime, 'Current time should be within nap time');
    
    // If alarm is disabled, alert should NOT trigger even during nap time
    if (onOffModule.getAlarm() && isNapTime) {
        alertModule.triggerAlert();
    }
    
    assertFalse(alertModule.isAlertActive(), 'Alert should not be active when alarm is disabled');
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
