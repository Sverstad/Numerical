CC = gcc
CFLAGS = -O2 -Wall -Wextra -std=c11 -MMD -MP -Iinclude -Iinternal
LDFLAGS =
LDLIBS =

MAKEFLAGS += --no-print-directory

SRC_DIR = csrc
BUILD_DIR = build
SHARED_LIB_DIR = numerical/lib

SOURCES := $(wildcard $(SRC_DIR)/*.c)

OBJECTS = $(patsubst $(SRC_DIR)/%.c,$(BUILD_DIR)/%.o,$(SOURCES))
DEPS = $(OBJECTS:.o=.d) $(patsubst $(TEST_DIR)/%.c,$(TEST_BUILD_DIR)/%.d,$(TEST_SOURCES))

TEST_TIMEOUT_MS ?= 5000
TEST_DIR = test/c
TEST_BUILD_DIR = $(BUILD_DIR)/test
TEST_CFLAGS := $(CFLAGS) -I$(TEST_DIR)/internal

TEST_SOURCES = $(wildcard $(TEST_DIR)/*.c)
TEST_RUNNER_SOURCE = $(TEST_DIR)/internal/test_runner.c
ifeq ($(OS),Windows_NT)
TEST_EXECUTABLES = $(patsubst $(TEST_DIR)/%.c,$(TEST_BUILD_DIR)/%.exe,$(TEST_SOURCES))
else
TEST_EXECUTABLES = $(patsubst $(TEST_DIR)/%.c,$(TEST_BUILD_DIR)/%,$(TEST_SOURCES))
endif

CLEAN_DIRS = $(BUILD_DIR) \
	$(SHARED_LIB_DIR) \
	.pytest_cache \
	numerical/__pycache__ \
	test/python/__pycache__ \
	numerical.egg-info

PYTHON ?= python

-include $(DEPS)

ifeq ($(OS),Windows_NT)
# Windows
TARGET = $(SHARED_LIB_DIR)/numerical.dll
LDFLAGS += -shared
LDLIBS += -lm

else
UNAME_S := $(shell uname -s)

ifeq ($(UNAME_S),Darwin)
# macOS
TARGET = $(SHARED_LIB_DIR)/libnumerical.dylib
CFLAGS += -fPIC
LDFLAGS += -dynamiclib
LDLIBS += -lm

else ifeq ($(UNAME_S),Linux)
# Linux
TARGET = $(SHARED_LIB_DIR)/libnumerical.so
CFLAGS += -fPIC
LDFLAGS += -shared
LDLIBS += -lm

else
$(error Unsupported platform: $(UNAME_S))
endif

endif

ifeq ($(OS),Windows_NT)
ESC := 
else
ESC := \033
endif

YELLOW := $(ESC)[33m
GREEN  := $(ESC)[32m
RED    := $(ESC)[31m
RESET  := $(ESC)[0m

.DEFAULT_GOAL := dummy

.PHONY: dummy all clean rebuild

dummy:
ifeq ($(OS),Windows_NT)
	@"$(MAKE)" -q $(TARGET) && echo $(YELLOW)[BUILD]$(RESET) Nothing to do (up to date). || "$(MAKE)" all
else
	@$(MAKE) -q $(TARGET) && echo "$(YELLOW)[BUILD]$(RESET) Nothing to do (up to date)." || $(MAKE) all
endif

all: $(TARGET)

$(TARGET): $(OBJECTS)
ifeq ($(OS),Windows_NT)
	@echo $(YELLOW)[LD]$(RESET) $(notdir $@)
else
	@echo "$(YELLOW)[LD]$(RESET) $(notdir $@)"
endif
	@$(CC) $(LDFLAGS) -o $@ $^ $(LDLIBS)
ifeq ($(OS),Windows_NT)
	@echo. && echo $(GREEN)[BUILD]$(RESET) Successfully built target at $@ && echo.
else
	@echo;
	@echo "$(GREEN)[BUILD]$(RESET) Successfully built target at $@"
	@echo;
endif

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c
ifeq ($(OS),Windows_NT)
	@if not exist "$(BUILD_DIR)" mkdir "$(BUILD_DIR)"
	@if not exist "$(SHARED_LIB_DIR)" mkdir "$(SHARED_LIB_DIR)"
	@echo $(YELLOW)[CC]$(RESET) $(notdir $<)
else
	@mkdir -p $(BUILD_DIR)
	@mkdir -p $(SHARED_LIB_DIR)
	@echo "$(YELLOW)[CC]$(RESET) $(notdir $<)"
endif
	@$(CC) $(CFLAGS) -c $< -o $@

ifeq ($(OS),Windows_NT)
clean:
	@setlocal EnableDelayedExpansion & \
	set FOUND=0 & \
	(for %%D in ($(CLEAN_DIRS)) do ( \
		if exist "%%D\." ( \
			set FOUND=1 & \
			echo $(YELLOW)[CLEAN]$(RESET) Removing %%D & \
			rmdir /S /Q "%%D" \
		) \
	)) & call cmd /c "if %%FOUND%% EQU 0 echo $(YELLOW)[CLEAN]$(RESET) Nothing to remove."
else
clean:
	@found=0; \
	for dir in $(CLEAN_DIRS); do \
		if [ -d "$$dir" ]; then \
			found=1; \
			echo "$(YELLOW)[CLEAN]$(RESET) Removing $$dir"; \
			rm -rf "$$dir"; \
		fi; \
	done; \
	if [ $$found -eq 0 ]; then \
		echo "$(YELLOW)[CLEAN]$(RESET) Nothing to remove."; \
	fi
endif

rebuild:
	@$(MAKE) clean
	@$(MAKE) all

.PHONY: test test-c test-python

ifeq ($(OS),Windows_NT)

TEST_RUNNER = $(TEST_BUILD_DIR)/test_runner.exe

$(TEST_BUILD_DIR)/%.exe: $(TEST_DIR)/%.c $(OBJECTS)
	@if not exist "$(TEST_BUILD_DIR)" mkdir "$(TEST_BUILD_DIR)"
	@echo $(YELLOW)[CC]$(RESET) $(notdir $<)
	@$(CC) $(TEST_CFLAGS) -o $@ $< $(OBJECTS) $(LDLIBS)

$(TEST_RUNNER): $(TEST_RUNNER_SOURCE)
	@if not exist "$(TEST_BUILD_DIR)" mkdir "$(TEST_BUILD_DIR)"
	@echo $(YELLOW)[CC]$(RESET) Test runner
	@$(CC) $(TEST_CFLAGS) -o $@ $<

test-c: $(TEST_RUNNER) $(TEST_EXECUTABLES)
	@echo. & echo $(YELLOW)[TEST]$(RESET) Running test suite... & echo.
	@$(TEST_RUNNER) --timeout $(TEST_TIMEOUT_MS) $(TEST_EXECUTABLES)

else

TEST_RUNNER = $(TEST_BUILD_DIR)/test_runner

$(TEST_BUILD_DIR)/%: $(TEST_DIR)/%.c $(OBJECTS)
	@mkdir -p $(TEST_BUILD_DIR)
	@echo "$(YELLOW)[CC]$(RESET) $(notdir $<)"
	@$(CC) $(TEST_CFLAGS) -o $@ $< $(OBJECTS) $(LDLIBS)

$(TEST_RUNNER): $(TEST_RUNNER_SOURCE)
	@mkdir -p $(TEST_BUILD_DIR)
	@echo "$(YELLOW)[CC]$(RESET) Test runner"
	@$(CC) $(TEST_CFLAGS) -o $@ $<

test-c: $(TEST_RUNNER) $(TEST_EXECUTABLES)
	@echo
	@echo "$(YELLOW)[TEST]$(RESET) Running C test suite..."
	@echo
	@$(TEST_RUNNER) --timeout $(TEST_TIMEOUT_MS) $(TEST_EXECUTABLES)

endif

test-python: $(TARGET)
ifeq ($(OS),Windows_NT)
	@echo $(YELLOW)[TEST]$(RESET) Running Python test suite... & echo.
else
	@echo "$(YELLOW)[TEST]$(RESET) Running Python test suite..."
	@echo
endif
	@pytest

test:
ifeq ($(OS),Windows_NT)
	@setlocal EnableDelayedExpansion & \
	set status=0 & \
	"$(MAKE)" test-c 2>NUL || set status=1 & \
	"$(MAKE)" test-python 2>NUL || set status=1 & \
	exit /b !status!
else
	@status=0; \
	$(MAKE) test-c 2>/dev/null || status=1; \
	$(MAKE) test-python 2>/dev/null || status=1; \
	exit $$status
endif

.PHONY: install uninstall

ifeq ($(OS),Windows_NT)

install: $(TARGET)
	@echo $(YELLOW)[INSTALL]$(RESET) Installing package...
	@"$(PYTHON)" -m pip install ./ > NUL && \
	echo $(GREEN)[INSTALL]$(RESET) Successfully installed the Python package || \
	(echo $(RED)[INSTALL]$(RESET) Failed to install the Python package && exit 1)

uninstall:
	@echo $(YELLOW)[UNINSTALL]$(RESET) Uninstalling package...
	@"$(PYTHON)" -m pip uninstall -y numerical > NUL && \
	echo $(GREEN)[UNINSTALL]$(RESET) Successfully uninstalled the Python package || \
	(echo $(RED)[UNINSTALL]$(RESET) Failed to uninstall the Python package && exit 1)

else

install: $(TARGET)
	@echo "$(YELLOW)[INSTALL]$(RESET) Installing package..."
	@"$(PYTHON)" -m pip install ./ > /dev/null && \
	echo "$(GREEN)[INSTALL]$(RESET) Successfully installed the Python package" || \
	(echo "$(RED)[INSTALL]$(RESET) Failed to install the Python package" && exit 1)

uninstall:
	@echo "$(YELLOW)[UNINSTALL]$(RESET) Uninstalling package..."
	@"$(PYTHON)" -m pip uninstall -y numerical > /dev/null && \
	echo "$(GREEN)[UNINSTALL]$(RESET) Successfully uninstalled the Python package" || \
	(echo "$(RED)[UNINSTALL]$(RESET) Failed to uninstall the Python package" && exit 1)

endif
