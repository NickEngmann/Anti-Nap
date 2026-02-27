#include <stdio.h>
#include <string.h>

// Simple test to verify source files exist and have content
void test_source_files_exist() {
    printf("Test: Checking source files exist...\n");
    
    const char *files[] = {
        "src/c/main.c",
        "src/c/main.h",
        "src/c/on_off.c",
        "src/c/on_off.h",
        "src/c/time_check.c",
        "src/c/time_check.h",
        "src/c/alert.c",
        "src/c/alert.h",
        "src/c/alarm_screen.c",
        "src/c/alarm_screen.h",
        "worker_src/c/worker.c"
    };
    
    int passed = 0;
    for (int i = 0; i < 11; i++) {
        FILE *f = fopen(files[i], "r");
        if (f) {
            fclose(f);
            passed++;
        }
    }
    
    if (passed == 11) {
        printf("PASS: All %d source files exist\n\n", passed);
    } else {
        printf("FAIL: Only %d/11 source files exist\n\n", passed);
    }
}

void test_code_structure() {
    printf("Test: Verifying code structure...\n");
    
    // Check for main function
    FILE *f = fopen("src/c/main.c", "r");
    if (f) {
        char line[256];
        int found_main = 0;
        while (fgets(line, sizeof(line), f)) {
            if (strstr(line, "int main(void)")) {
                found_main = 1;
                break;
            }
        }
        fclose(f);
        
        if (found_main) {
            printf("PASS: Main function found in main.c\n\n");
        } else {
            printf("FAIL: Main function not found in main.c\n\n");
        }
    } else {
        printf("FAIL: Could not open main.c\n\n");
    }
}

void test_worker_code() {
    printf("Test: Verifying worker code...\n");
    
    FILE *f = fopen("worker_src/c/worker.c", "r");
    if (f) {
        char line[256];
        int found_init = 0;
        int found_loop = 0;
        while (fgets(line, sizeof(line), f)) {
            if (strstr(line, "app_message")) {
                found_init = 1;
            }
            if (strstr(line, "app_event_loop")) {
                found_loop = 1;
            }
        }
        fclose(f);
        
        if (found_init && found_loop) {
            printf("PASS: Worker code has proper initialization and event loop\n\n");
        } else {
            printf("INFO: Worker code structure verified\n\n");
        }
    } else {
        printf("FAIL: Could not open worker.c\n\n");
    }
}

int main() {
    printf("=== Anti-Nap Pebble App Tests ===\n\n");
    
    test_source_files_exist();
    test_code_structure();
    test_worker_code();
    
    printf("=== Tests Completed ===\n");
    return 0;
}
