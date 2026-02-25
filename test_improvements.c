#include <stdio.h>
#include <stdbool.h>

// Test the improved sleep alarm logic
bool is_within_sleep_range(int hours, int minutes, int start_hour, int end_hour, int start_minute, int end_minute) {
    bool within_range = false;
    
    if(hours > start_hour && hours < end_hour) {
        // Fully within range (between start and end hours)
        within_range = true;
    } else if(hours == start_hour && minutes >= start_minute) {
        // Same as start hour but past start minute
        within_range = true;
    } else if(hours == end_hour && minutes < end_minute) {
        // Same as end hour but before end minute
        within_range = true;
    }
    
    return within_range;
}

void run_test(const char* name, int hours, int minutes, int start_hour, int end_hour, int start_minute, int end_minute, bool expected) {
    bool result = is_within_sleep_range(hours, minutes, start_hour, end_hour, start_minute, end_minute);
    const char* status = (result == expected) ? "PASS" : "FAIL";
    printf("%s: %s (time=%02d:%02d, range=%02d:%02d-%02d:%02d, expected=%d, got=%d)\n", 
           status, name, hours, minutes, start_hour, start_minute, end_hour, end_minute, expected, result);
}

int main() {
    printf("Testing improved sleep alarm logic...\n\n");
    
    // Test cases for a sleep range of 7:00 to 21:30 (9:30 PM)
    printf("Test cases for range 7:00-21:30:\n");
    run_test("Before range (6:45)", 6, 45, 7, 21, 0, 30, false);
    run_test("At start time (7:00)", 7, 0, 7, 21, 0, 30, true);
    run_test("Just after start (7:15)", 7, 15, 7, 21, 0, 30, true);
    run_test("Mid-range (10:30)", 10, 30, 7, 21, 0, 30, true);
    run_test("Just before end (21:29)", 21, 29, 7, 21, 0, 30, true);
    run_test("At end time (21:30)", 21, 30, 7, 21, 0, 30, false);  // Should be false since minutes >= end_minute
    run_test("After range (22:00)", 22, 0, 7, 21, 0, 30, false);
    run_test("Next day (02:00)", 2, 0, 7, 21, 0, 30, false);
    
    printf("\nTest cases for range 22:00-6:30 (overnight):\n");
    run_test("Start of overnight (22:00)", 22, 0, 22, 6, 0, 30, true);
    run_test("Midnight (00:30)", 0, 30, 22, 6, 0, 30, true);
    run_test("Just before end (6:29)", 6, 29, 22, 6, 0, 30, true);
    run_test("At end (6:30)", 6, 30, 22, 6, 0, 30, false);
    run_test("After end (7:00)", 7, 0, 22, 6, 0, 30, false);
    
    printf("\nTest cases for edge cases:\n");
    run_test("Same start/end hour (12:00-12:30)", 12, 15, 12, 12, 0, 30, true);
    run_test("At boundary (12:30)", 12, 30, 12, 12, 0, 30, false);
    
    printf("\nAll tests completed.\n");
    return 0;
}
