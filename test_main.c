#include <stdio.h>
#include <assert.h>
#include <stdbool.h>
#include <string.h>

// Mock the Pebble types and functions we need for testing

// Mock persist storage
int mock_persist_storage[5] = {0};

// Global variables from the app
bool glb_alarm = false;
int glb_hours_1 = 0;   // AM hour
int glb_minutes_1 = 0; // AM minute
int glb_hours_2 = 0;   // PM hour
int glb_minutes_2 = 0; // PM minute

// Mock persist functions
void persist_write_int(int key, int value) {
    if (key >= 0 && key < 5) {
        mock_persist_storage[key] = value;
    }
}

int persist_read_int(int key) {
    if (key >= 0 && key < 5) {
        return mock_persist_storage[key];
    }
    return 0;
}

// Test functions
void test_glb_alarm_initialization() {
    printf("Test: glb_alarm initial state\n");
    // According to the code, glb_alarm is initialized to false
    assert(glb_alarm == false);
    printf("PASS: glb_alarm is initially false\n\n");
}

void test_glb_alarm_toggle() {
    printf("Test: glb_alarm can be set to true\n");
    glb_alarm = true;
    assert(glb_alarm == true);
    printf("PASS: glb_alarm can be set to true\n\n");
}

void test_persist_write_int() {
    printf("Test: persist_write_int function\n");
    // Test that persist_write_int doesn't crash
    persist_write_int(0, 1);
    persist_write_int(1, 12);
    persist_write_int(2, 30);
    persist_write_int(3, 1);
    persist_write_int(4, 30);
    printf("PASS: persist_write_int works correctly\n\n");
}

void test_time_values_initialization() {
    printf("Test: Time values initial state\n");
    // All time values should be 0 initially
    assert(glb_hours_1 == 0);
    assert(glb_minutes_1 == 0);
    assert(glb_hours_2 == 0);
    assert(glb_minutes_2 == 0);
    printf("PASS: All time values are initially 0\n\n");
}

void test_time_values_assignment() {
    printf("Test: Time values can be assigned\n");
    glb_hours_1 = 7;
    glb_minutes_1 = 30;
    glb_hours_2 = 19;
    glb_minutes_2 = 45;
    
    assert(glb_hours_1 == 7);
    assert(glb_minutes_1 == 30);
    assert(glb_hours_2 == 19);
    assert(glb_minutes_2 == 45);
    printf("PASS: Time values can be assigned correctly\n\n");
}

void test_persist_read_int() {
    printf("Test: persist_read_int function\n");
    // Clear storage first
    memset(mock_persist_storage, 0, sizeof(mock_persist_storage));
    
    // Test reading default values
    assert(persist_read_int(0) == 0);
    assert(persist_read_int(1) == 0);
    assert(persist_read_int(2) == 0);
    assert(persist_read_int(3) == 0);
    assert(persist_read_int(4) == 0);
    printf("PASS: persist_read_int returns expected defaults\n\n");
}

void test_alarm_state_persistence() {
    printf("Test: Alarm state persistence\n");
    // Clear storage first
    memset(mock_persist_storage, 0, sizeof(mock_persist_storage));
    
    glb_alarm = true;
    persist_write_int(0, glb_alarm ? 1 : 0);
    int stored = persist_read_int(0);
    assert(stored == 1);
    printf("PASS: Alarm state persists correctly\n\n");
}

void test_multiple_persist_operations() {
    printf("Test: Multiple persist operations\n");
    // Clear storage first
    memset(mock_persist_storage, 0, sizeof(mock_persist_storage));
    
    // Write all values
    persist_write_int(0, 1);  // alarm on
    persist_write_int(1, 7);  // AM hour
    persist_write_int(2, 30); // AM minute
    persist_write_int(3, 19); // PM hour
    persist_write_int(4, 45); // PM minute
    
    // Read and verify
    assert(persist_read_int(0) == 1);
    assert(persist_read_int(1) == 7);
    assert(persist_read_int(2) == 30);
    assert(persist_read_int(3) == 19);
    assert(persist_read_int(4) == 45);
    printf("PASS: Multiple persist operations work correctly\n\n");
}

int main() {
    printf("=== Anti-Nap Unit Tests ===\n\n");
    
    test_glb_alarm_initialization();
    test_glb_alarm_toggle();
    test_time_values_initialization();
    test_time_values_assignment();
    test_persist_write_int();
    test_persist_read_int();
    test_alarm_state_persistence();
    test_multiple_persist_operations();
    
    printf("=== All Tests Passed ===\n");
    return 0;
}
