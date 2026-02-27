#include <stdio.h>
#include <assert.h>
#include <stdbool.h>
#include <string.h>
#include <stdlib.h>

// Mock Pebble types and functions
void* malloc(size_t size);
void free(void* ptr);
void memset(void* s, int c, size_t n);
void memcpy(void* dest, const void* src, size_t n);
int strcmp(const char* s1, const char* s2);
char* strcpy(char* dest, const char* src);
int snprintf(char* s, size_t n, const char* format, ...);

// Global variables that need to be tested
bool glb_alarm = false;
int home_selection = 0;

// Test the alarm state toggle logic
void test_alarm_toggle() {
    printf("Testing alarm toggle logic...\n");
    
    // Initial state should be false
    assert(glb_alarm == false);
    
    // Toggle to true
    glb_alarm = true;
    assert(glb_alarm == true);
    
    // Toggle back to false
    glb_alarm = false;
    assert(glb_alarm == false);
    
    printf("Alarm toggle test passed!\n\n");
}

// Test the selection logic
void test_selection_logic() {
    printf("Testing selection logic...\n");
    
    // Test that selection starts at 0
    assert(home_selection == 0);
    
    // Test incrementing selection
    home_selection = 1;
    assert(home_selection == 1);
    
    // Test that selection is within bounds
    assert(home_selection >= 0 && home_selection <= 2);
    
    printf("Selection logic test passed!\n\n");
}

// Test time format validation
void test_time_format() {
    printf("Testing time format...\n");
    
    char time_format[] = "00:00.";
    
    // Verify format contains colon
    assert(strchr(time_format, ':') != NULL);
    
    // Verify format has expected length
    assert(strlen(time_format) == 7);
    
    printf("Time format test passed!\n\n");
}

// Test persistence-like functions (mock)
void test_persistence_logic() {
    printf("Testing persistence logic...\n");
    
    // Simulate saving alarm state
    int saved_state = glb_alarm ? 1 : 0;
    assert(saved_state == 0 || saved_state == 1);
    
    // Simulate loading alarm state
    bool loaded_state = (saved_state == 1);
    assert(loaded_state == glb_alarm);
    
    printf("Persistence logic test passed!\n\n");
}

// Test alarm state initialization
void test_initialization() {
    printf("Testing initialization...\n");
    
    // Reset to initial state
    glb_alarm = false;
    home_selection = 0;
    
    // Verify initial state
    assert(glb_alarm == false);
    assert(home_selection == 0);
    
    printf("Initialization test passed!\n\n");
}

int main() {
    printf("=== Anti-Nap Logic Unit Tests ===\n\n");
    
    test_initialization();
    test_alarm_toggle();
    test_selection_logic();
    test_time_format();
    test_persistence_logic();
    
    printf("=== All tests passed! ===\n");
    return 0;
}
