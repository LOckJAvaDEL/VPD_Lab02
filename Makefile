# Windows + MinGW-w64. Invoke from Git Bash: mingw32-make run
TOOLS ?= $(abspath ../../work/tools)
CC := "$(TOOLS)/gcc/mingw64/bin/gcc.exe"
CXX := "$(TOOLS)/gcc/mingw64/bin/g++.exe"
PYTHON ?= C:/Users/Daniil/.cache/codex-runtimes/codex-primary-runtime/dependencies/python/python.exe
# A native Windows shell makes the build usable from Git Bash and PowerShell alike.
SHELL := cmd.exe
.SHELLFLAGS := /d /c
CFLAGS := -std=c17 -Wall -Wextra -Wpedantic -g
CPPFLAGS := -DLAB2_NO_STANDALONE
SRC := main.c device.c timer.c types.c arrays.c
DEBUG_OBJ := $(SRC:%.c=.build/debug/%.o)
RELEASE_OBJ := $(SRC:%.c=.build/release/%.o)
HEADERS := device.h timer.h demos.h workload_config.h
.DEFAULT_GOAL := debug
.PHONY: all debug release run run-release demos prepare clean

all: debug release
debug: .build/vpd_lab2_O0.exe
release: .build/vpd_lab2_O2.exe

prepare:
	@if not exist ".build\debug" mkdir ".build\debug"
	@if not exist ".build\release" mkdir ".build\release"

.build/debug/%.o: %.c $(HEADERS) | prepare
	$(CC) $(CPPFLAGS) $(CFLAGS) -O0 -c $< -o $@

.build/release/%.o: %.c $(HEADERS) | prepare
	$(CC) $(CPPFLAGS) $(CFLAGS) -O2 -c $< -o $@

.build/vpd_lab2_O0.exe: $(DEBUG_OBJ)
	$(CC) $^ -o $@

.build/vpd_lab2_O2.exe: $(RELEASE_OBJ)
	$(CC) $^ -o $@

run: debug
	".build/vpd_lab2_O0.exe" $(ARGS)

run-release: release
	".build/vpd_lab2_O2.exe" $(ARGS)

demos: | prepare
	$(CC) $(CFLAGS) types.c -o .build/types.exe
	$(CC) $(CFLAGS) arrays.c -o .build/arrays.exe
	$(CC) $(CFLAGS) ascii_arrays.c -o .build/ascii_arrays.exe
	$(CC) $(CFLAGS) io_demo.c -o .build/io_demo.exe
	$(CC) $(CFLAGS) operators.c -o .build/operators.exe
	$(CC) $(CFLAGS) macros.c -o .build/macros.exe
	$(CC) $(CFLAGS) foreach.c -o .build/foreach_c.exe
	$(CXX) -std=c++17 -Wall -Wextra -Wpedantic foreach.cpp -o .build/foreach_cpp.exe

clean:
	"$(PYTHON)" tools/clean.py
