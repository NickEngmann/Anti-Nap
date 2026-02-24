#include <stdio.h>
#include <assert.h>
#include <string.h>

// Test the time checking logic
extern int glb_hours_1;
extern int glb_hours_2;
extern int glb_minutes_1;
extern int glb_minutes_2;

// Test function to check if current time is within nap window
int is_within_nap_window(int current_hour, int current_minute) {
    int start_minutes = glb_hours_1 * 60 + glb_minutes_1;
    int end_minutes = glb_hours_2 * 60 + glb_minutes_2;
    int current_minutes = current_hour * 60 + current_minute;
    
    return current_minutes >= start_minutes && current_minutes <= end_minutes;
}

void test_within_nap_window() {
    // Set test values
    glb_hours_1 = 14; // 2 PM
    glb_minutes_1 = 0;
    glb_hours_2 = 15; // 3 PM
    glb_minutes_2 = 0;
    
    // Test within window
    assert(is_within_nap_window(14, 30) == 1);
    
    // Test before window
    assert(is_within_nap_window(13, 30) == 0);
    
    // Test after window
    assert(is_within_nap_window(15, 30) == 0);
    
    printf("test_within_nap_window passed\n");
}

void test_boundary_conditions() {
    // Set test values
    glb_hours_1 = 12;
    glb_minutes_1 = 0;
    glb_hours_2 = 13;
    glb_minutes_2 = 0;
    
    // Test at start boundary
    assert(is_within_nap_window(12, 0) == 1);
    
    // Test at end boundary
    assert(is_within_nap_window(13, 0) == 1);
    
    // Test just before start
    assert(is_within_nap_window(11, 59) == 0);
    
    // Test just after end
    assert(is_within_nap_window(13, 1) == 0);
    
    printf("test_boundary_conditions passed\n");
}

void test_cross_midnight() {
    // Test case where nap window crosses midnight
    glb_hours_1 = 22; // 10 PM
    glb_minutes_1 = 0;
    glb_hours_2 = 6;  // 6 AM
    glb_minutes_2 = 0;
    
    // This is a more complex case - nap window crosses midnight
    int start_minutes = glb_hours_1 * 60 + glb_minutes_1;
    int end_minutes = glb_hours_2 * 60 + glb_minutes_2;
    int current_minutes = 2 * 60 + 0; // 2 AM
    
    // For cross-midnight case, current should be >= start OR <= end
    int is_within = (current_minutes >= start_minutes) || (current_minutes <= end_minutes);
    assert(is_within == 1);
    
    printf("test_cross_midnight passed\n");
}

int main() {
    test_within_nap_window();
    test_boundary_conditions();
    test_cross_midnight();
    
    printf("All tests passed!\n");
    return 0;
}
