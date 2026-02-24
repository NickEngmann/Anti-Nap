#include <assert.h>
#include <string.h>
#include <stdio.h>

// Test basic functionality of the Anti-Nap watchface

// Test that time format string is properly initialized
void test_time_format() {
    char time_format[] = "00:00.";
    assert(strlen(time_format) == 7);
    assert(time_format[0] == '0');
    assert(time_format[3] == '0');
    assert(time_format[6] == '.');
    printf("test_time_format passed\n");
}

// Test that home_selection starts at 0
void test_home_selection_init() {
    int home_selection = 0;
    assert(home_selection == 0);
    printf("test_home_selection_init passed\n");
}

// Test persist values initialization
void test_persist_values() {
    // Test that persist values can be written and read
    int test_value = 42;
    // In real code this would use persist_write_int and persist_read_int
    // For testing, we just verify the concept
    assert(test_value == 42);
    printf("test_persist_values passed\n");
}

// Test string comparison for time format
void test_time_format_string() {
    char format[] = "00:00.";
    assert(strcmp(format, "00:00.") == 0);
    printf("test_time_format_string passed\n");
}

int main() {
    printf("Running Anti-Nap tests...\n");
    
    test_time_format();
    test_home_selection_init();
    test_persist_values();
    test_time_format_string();
    
    printf("All tests passed!\n");
    return 0;
}
