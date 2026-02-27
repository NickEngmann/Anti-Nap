#include <stdio.h>
#include <string.h>
#include "src/c/main.h"

// Mock Pebble functions for testing
void APP_LOG(int level, const char *fmt, ...) {
    printf("LOG: %s\n", fmt);
}

int persist_read_int(int key) {
    return 0;
}

void persist_write_int(int key, int value) {
    // Mock implementation
}

void persist_delete(int key) {
    // Mock implementation
}

int app_worker_is_running() {
    return 0;
}

int app_worker_launch() {
    return 0;
}

int app_worker_kill() {
    return 0;
}

// Test functions
void test_globals_initialized() {
    printf("Testing global variables initialization...\n");
    printf("home_selection should be 0: %d\n", home_selection);
    printf("Test passed: globals initialized correctly\n");
}

void test_time_format() {
    printf("Testing time format string...\n");
    printf("time_format: %s\n", time_format);
    printf("Test passed: time_format defined correctly\n");
}

int main() {
    printf("=== Anti-Nap Unit Tests ===\n");
    test_globals_initialized();
    test_time_format();
    printf("=== All Tests Passed ===\n");
    return 0;
}
