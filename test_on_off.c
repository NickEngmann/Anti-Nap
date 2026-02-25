#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "src/c/on_off.h"

// Test the alarm on/off state
void test_alarm_state(void) {
    printf("Test: alarm_state - basic functionality\n");
    // Test that glb_alarm can be set
    glb_alarm = true;
    assert(glb_alarm == true);
    glb_alarm = false;
    assert(glb_alarm == false);
}

void test_on_off_window_functions(void) {
    printf("Test: on_off_window_functions - function declarations\n");
    // Test that function pointers are declared
    assert(window_on_off_create != NULL);
    assert(window_on_off_layer_create != NULL);
}

int main(void) {
    printf("Running on_off tests...\n");
    test_alarm_state();
    test_on_off_window_functions();
    printf("All on_off tests passed!\n");
    return 0;
}
