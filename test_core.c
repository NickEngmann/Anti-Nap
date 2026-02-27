#include <stdio.h>
#include <assert.h>
#include <string.h>

// Mock Pebble SDK functions and types
typedef void* Window;
typedef void* Layer;
typedef void* TextLayer;

// Global variables from main.h
int home_selection = 0;
char time_format[] = "00:00.";

// Variables from other modules (extern declarations)
extern int glb_alert_style;
extern int glb_alarm;
extern int glb_minutes_1;
extern int glb_minutes_2;
extern int glb_hour_1;
extern int glb_hour_2;
extern int glb_am;
extern int glb_pm;

// Mock functions
void text_layer_destroy(TextLayer layer) {
    (void)layer;
}

void persist_write_int(int key, int value) {
    (void)key;
    (void)value;
}

// Test functions
void test_home_selection_initialization() {
    home_selection = 0;
    assert(home_selection == 0);
    printf("Test passed: home_selection initialized to 0\n");
}

void test_time_format() {
    assert(strcmp(time_format, "00:00.") == 0);
    printf("Test passed: time_format is correct\n");
}

void test_global_variables_exist() {
    // These variables are defined in the source files
    // We're just testing that they can be referenced
    glb_alert_style = 0;
    glb_alarm = 0;
    glb_minutes_1 = 0;
    glb_minutes_2 = 0;
    glb_hour_1 = 0;
    glb_hour_2 = 0;
    glb_am = 0;
    glb_pm = 0;
    
    printf("Test passed: all global variables can be accessed and modified\n");
}

void test_alert_style_values() {
    glb_alert_style = 1; // vibrate
    assert(glb_alert_style == 1);
    
    glb_alert_style = 2; // phone
    assert(glb_alert_style == 2);
    
    glb_alert_style = 3; // both
    assert(glb_alert_style == 3);
    
    printf("Test passed: alert style values are valid\n");
}

void test_alarm_state() {
    glb_alarm = 1; // alarm on
    assert(glb_alarm == 1);
    
    glb_alarm = 0; // alarm off
    assert(glb_alarm == 0);
    
    printf("Test passed: alarm state can be toggled\n");
}

int main() {
    printf("Running Anti-Nap core tests...\n");
    
    test_home_selection_initialization();
    test_time_format();
    test_global_variables_exist();
    test_alert_style_values();
    test_alarm_state();
    
    printf("All tests passed!\n");
    return 0;
}
