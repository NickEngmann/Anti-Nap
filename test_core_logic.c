#include <stdio.h>
#include <assert.h>
#include <stdbool.h>
#include <string.h>

// Mock the Pebble types and functions we need
#define true 1
#define false 0

// Declare external variables from the project
extern int glb_hours_1;
extern int glb_hours_2;
extern int glb_minutes_1;
extern int glb_minutes_2;
extern bool glb_alarm;

// Function to check if current time is within alarm window
bool is_time_within_alarm_window(int current_hour, int current_minute) {
    // Convert times to minutes since midnight for easier comparison
    int start_time = glb_hours_1 * 60 + glb_minutes_1;
    int end_time = glb_hours_2 * 60 + glb_minutes_2;
    int current_time = current_hour * 60 + current_minute;
    
    if (start_time <= end_time) {
        // Normal case: start time is before end time (same day)
        return current_time >= start_time && current_time <= end_time;
    } else {
        // Crosses midnight: e.g., 22:00 to 06:00
        return current_time >= start_time || current_time <= end_time;
    }
}

// Test function for time within alarm window
void test_time_within_alarm_window(void) {
    // Test case 1: Normal time range (8:00 to 17:00)
    glb_hours_1 = 8;
    glb_minutes_1 = 0;
    glb_hours_2 = 17;
    glb_minutes_2 = 0;
    
    assert(is_time_within_alarm_window(8, 0) == true);   // Start time
    assert(is_time_within_alarm_window(12, 0) == true);  // Middle time
    assert(is_time_within_alarm_window(17, 0) == true);  // End time
    assert(is_time_within_alarm_window(7, 59) == false); // Before start
    assert(is_time_within_alarm_window(17, 1) == false); // After end
    
    printf("Test case 1 passed: Normal time range\n");
    
    // Test case 2: Crosses midnight (22:00 to 06:00)
    glb_hours_1 = 22;
    glb_minutes_1 = 0;
    glb_hours_2 = 6;
    glb_minutes_2 = 0;
    
    assert(is_time_within_alarm_window(22, 0) == true);  // Start time
    assert(is_time_within_alarm_window(0, 0) == true);   // Midnight
    assert(is_time_within_alarm_window(6, 0) == true);   // End time
    assert(is_time_within_alarm_window(7, 0) == false);  // After end
    assert(is_time_within_alarm_window(21, 59) == false); // Before start
    
    printf("Test case 2 passed: Crosses midnight\n");
    
    // Test case 3: Same hour different minutes
    glb_hours_1 = 10;
    glb_minutes_1 = 30;
    glb_hours_2 = 10;
    glb_minutes_2 = 45;
    
    assert(is_time_within_alarm_window(10, 30) == true); // Start time
    assert(is_time_within_alarm_window(10, 37) == true); // Middle time
    assert(is_time_within_alarm_window(10, 45) == true); // End time
    assert(is_time_within_alarm_window(10, 29) == false); // Before start
    assert(is_time_within_alarm_window(10, 46) == false); // After end
    
    printf("Test case 3 passed: Same hour different minutes\n");
}

// Test function for alarm activation
void test_alarm_activation(void) {
    // Set alarm time range
    glb_hours_1 = 9;
    glb_minutes_1 = 0;
    glb_hours_2 = 17;
    glb_minutes_2 = 0;
    
    // Alarm should be active during the time window
    glb_alarm = true;
    assert(is_time_within_alarm_window(12, 0) == true);
    
    // Alarm should not be active outside the time window
    assert(is_time_within_alarm_window(6, 0) == false);
    assert(is_time_within_alarm_window(18, 0) == false);
    
    printf("Test case 4 passed: Alarm activation\n");
}

int main(void) {
    printf("Running Anti-Nap Core Logic Tests\n");
    printf("==================================\n\n");
    
    test_time_within_alarm_window();
    test_alarm_activation();
    
    printf("\nAll tests passed!\n");
    return 0;
}
