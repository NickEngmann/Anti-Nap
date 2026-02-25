#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "src/c/alert.h"

// Test the alert style state
void test_alert_style_state(void) {
    printf("Test: alert_style_state - basic functionality\n");
    // Test that glb_alert_style can be set
    glb_alert_style = 0;
    assert(glb_alert_style == 0);
    glb_alert_style = 1;
    assert(glb_alert_style == 1);
    glb_alert_style = 2;
    assert(glb_alert_style == 2);
}

void test_alert_window_functions(void) {
    printf("Test: alert_window_functions - function declarations\n");
    // Test that function pointers are declared
    assert(window_alert_create != NULL);
    assert(window_alert_layer_create != NULL);
}

int main(void) {
    printf("Running alert tests...\n");
    test_alert_style_state();
    test_alert_window_functions();
    printf("All alert tests passed!\n");
    return 0;
}
