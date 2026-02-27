# Test file for Anti-Nap Pebble app
# This file tests basic functionality of the application

import os
import re

def test_source_files_exist():
    """Verify all expected source files exist"""
    expected_files = [
        "src/c/main.c",
        "src/c/main.h",
        "src/c/on_off.c",
        "src/c/on_off.h",
        "src/c/time_check.c",
        "src/c/time_check.h",
        "src/c/alert.c",
        "src/c/alert.h",
        "src/c/alarm_screen.c",
        "src/c/alarm_screen.h"
    ]
    for filepath in expected_files:
        assert os.path.exists(filepath), f"Missing source file: {filepath}"

def test_main_function_exists():
    """Verify main function exists in main.c"""
    with open("src/c/main.c", "r") as f:
        content = f.read()
    assert "int main(void)" in content, "Main function not found in main.c"

def test_init_function_exists():
    """Verify init function exists"""
    with open("src/c/main.c", "r") as f:
        content = f.read()
    assert "void init()" in content or "init()" in content, "Init function not found"

def test_deinit_function_exists():
    """Verify deinit function exists"""
    with open("src/c/main.c", "r") as f:
        content = f.read()
    assert "void deinit()" in content or "deinit()" in content, "Deinit function not found"

def test_pebble_includes():
    """Verify Pebble SDK includes are present"""
    with open("src/c/main.c", "r") as f:
        content = f.read()
    assert "#include <pebble.h>" in content, "Pebble SDK include not found"

def test_global_variables_defined():
    """Verify global variables are defined in header files"""
    with open("src/c/on_off.h", "r") as f:
        content = f.read()
    assert "glb_alarm" in content, "glb_alarm variable not found"
    
    with open("src/c/time_check.h", "r") as f:
        content = f.read()
    assert "glb_hours_1" in content, "glb_hours_1 variable not found"
    assert "glb_hours_2" in content, "glb_hours_2 variable not found"
    assert "glb_minutes_1" in content, "glb_minutes_1 variable not found"
    assert "glb_minutes_2" in content, "glb_minutes_2 variable not found"

def test_window_functions_exist():
    """Verify window creation functions exist"""
    with open("src/c/time_check.c", "r") as f:
        content = f.read()
    assert "window_time_create" in content, "window_time_create function not found"
    assert "time_window_load" in content, "time_window_load function not found"
    assert "time_window_unload" in content, "time_window_unload function not found"

def test_click_handlers_exist():
    """Verify click handlers are implemented"""
    with open("src/c/on_off.c", "r") as f:
        content = f.read()
    assert "on_off_select_click_handler" in content, "on_off_select_click_handler not found"
    assert "on_off_up_click_handler" in content, "on_off_up_click_handler not found"
    assert "on_off_down_click_handler" in content, "on_off_down_click_handler not found"

def test_persist_functions_used():
    """Verify persistent storage is used for settings"""
    with open("src/c/time_check.c", "r") as f:
        content = f.read()
    assert "persist_write_int" in content, "persist_write_int not found"
    
    with open("src/c/on_off.c", "r") as f:
        content = f.read()
    assert "persist_write_int" in content, "persist_write_int not found in on_off.c"
