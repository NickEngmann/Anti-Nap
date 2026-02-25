# Test file for Anti-Nap Pebble application
import os
import sys

# Test that all source files exist
def test_source_files_exist():
    """Verify all expected C source files exist"""
    source_files = [
        "src/c/main.c",
        "src/c/on_off.c", 
        "src/c/alert.c",
        "src/c/time_check.c",
        "src/c/main.h",
        "src/c/time_check.h"
    ]
    
    for file in source_files:
        assert os.path.exists(file), f"Missing source file: {file}"

# Test that header files are properly included
def test_header_inclusions():
    """Verify header files can be found"""
    header_files = [
        "src/c/main.h",
        "src/c/on_off.h",
        "src/c/time_check.h",
        "src/c/alert.h"
    ]
    
    for file in header_files:
        assert os.path.exists(file), f"Missing header file: {file}"

# Test main.c has required functions
def test_main_c_structure():
    """Verify main.c has expected structure"""
    with open("src/c/main.c", "r") as f:
        content = f.read()
    
    # Check for main Pebble functions
    assert "init()" in content, "Missing init() function call"
    assert "deinit()" in content, "Missing deinit() function call"
    assert "app_event_loop()" in content, "Missing app_event_loop() call"

# Test time_check module exists
def test_time_check_module():
    """Verify time_check module has expected functions"""
    with open("src/c/time_check.c", "r") as f:
        content = f.read()
    
    assert "time_check" in content.lower(), "Missing time_check functionality"

# Test alert module exists  
def test_alert_module():
    """Verify alert module has expected functions"""
    with open("src/c/alert.c", "r") as f:
        content = f.read()
    
    assert "alert" in content.lower(), "Missing alert functionality"

# Test on_off module exists
def test_on_off_module():
    """Verify on_off module has expected functions"""
    with open("src/c/on_off.c", "r") as f:
        content = f.read()
    
    assert "on_off" in content.lower(), "Missing on_off functionality"
