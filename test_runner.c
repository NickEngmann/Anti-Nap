#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

// Include test modules
#include "test_time_check.c"
#include "test_on_off.c"
#include "test_alert.c"

int main(void) {
    printf("========================================\n");
    printf("Running Anti-Nap Test Suite\n");
    printf("========================================\n");
    
    // Run all test modules
    printf("\n--- Time Check Tests ---\n");
    test_time_in_range();
    test_time_format();
    
    printf("\n--- On/Off Tests ---\n");
    test_alarm_state();
    test_on_off_window_functions();
    
    printf("\n--- Alert Tests ---\n");
    test_alert_style_state();
    test_alert_window_functions();
    
    printf("\n========================================\n");
    printf("All tests passed successfully!\n");
    printf("========================================\n");
    return 0;
}
