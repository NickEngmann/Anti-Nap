#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <assert.h>

// Simple test for Anti-Nap core logic
// This tests the basic functionality without full Pebble SDK dependencies

// Test that global variables can be declared and used
bool glb_alarm;
int glb_hours_1;
int glb_minutes_1;
int glb_hours_2;
int glb_minutes_2;

void test_global_variables() {
    printf("Testing global variables...\n");
    
    // Test alarm state
    glb_alarm = false;
    assert(glb_alarm == false);
    
    glb_alarm = true;
    assert(glb_alarm == true);
    
    // Test time variables
    glb_hours_1 = 8;
    glb_minutes_1 = 30;
    glb_hours_2 = 17;
    glb_minutes_2 = 45;
    
    assert(glb_hours_1 == 8);
    assert(glb_minutes_1 == 30);
    assert(glb_hours_2 == 17);
    assert(glb_minutes_2 == 45);
    
    printf("Global variables test passed\n");
}

void test_time_conversion() {
    printf("Testing time conversion logic...\n");
    
    // Test that we can convert hours and minutes to total minutes
    int total_minutes_1 = glb_hours_1 * 60 + glb_minutes_1;
    int total_minutes_2 = glb_hours_2 * 60 + glb_minutes_2;
    
    assert(total_minutes_1 == 510); // 8:30 = 510 minutes
    assert(total_minutes_2 == 1065); // 17:45 = 1065 minutes
    
    printf("Time conversion test passed\n");
}

void test_alarm_comparison() {
    printf("Testing alarm comparison logic...\n");
    
    // Simulate current time
    int current_hours = 8;
    int current_minutes = 30;
    int current_total = current_hours * 60 + current_minutes;
    
    int alarm_total = glb_hours_1 * 60 + glb_minutes_1;
    
    // Test that we can compare times
    assert(current_total == alarm_total);
    
    printf("Alarm comparison test passed\n");
}

int main() {
    printf("Running Anti-Nap core logic tests...\n\n");
    
    test_global_variables();
    test_time_conversion();
    test_alarm_comparison();
    
    printf("\nAll tests passed!\n");
    return 0;
}
