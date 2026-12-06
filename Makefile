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
DEPS = $(OBJECTS:.o=.d)

TEST_DIR = test/c
TEST_BUILD_DIR = $(BUILD_DIR)/test

TEST_SOURCES = $(wildcard $(TEST_DIR)/*.c)
ifeq ($(OS),Windows_NT)
TEST_EXECUTABLES = $(patsubst $(TEST_DIR)/%.c,$(TEST_BUILD_DIR)/%.exe,$(TEST_SOURCES))
else
TEST_EXECUTABLES = $(patsubst $(TEST_DIR)/%.c,$(TEST_BUILD_DIR)/%,$(TEST_SOURCES))
endif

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

.DEFAULT_GOAL := dummy

.PHONY: dummy all clean rebuild

dummy:
	@"$(MAKE)" -q $(TARGET) && echo [BUILD] Nothing to do (up to date). || @"$(MAKE)" all

all: $(TARGET)

$(TARGET): $(OBJECTS)
	@echo [LD] $(notdir $@)
	@$(CC) $(LDFLAGS) -o $@ $^ $(LDLIBS)

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c
ifeq ($(OS),Windows_NT)
	@if not exist "$(BUILD_DIR)" mkdir "$(BUILD_DIR)"
	@if not exist "$(SHARED_LIB_DIR)" mkdir "$(SHARED_LIB_DIR)"
else
	@mkdir -p $(BUILD_DIR)
	@mkdir -p $(SHARED_LIB_DIR)
endif
	@echo [CC] $(notdir $<)
	@$(CC) $(CFLAGS) -c $< -o $@

ifeq ($(OS),Windows_NT)
clean:
	@echo [CLEAN] Removing $(BUILD_DIR)
	@if exist "$(BUILD_DIR)" rmdir /S /Q "$(BUILD_DIR)"
	@echo [CLEAN] Removing $(SHARED_LIB_DIR)
	@if exist "$(SHARED_LIB_DIR)" rmdir /S /Q "$(SHARED_LIB_DIR)"
else
clean:
	@echo [CLEAN] Removing $(BUILD_DIR)
	@rm -rf $(BUILD_DIR)
	@echo [CLEAN] Removing $(SHARED_LIB_DIR)
	@rm -rf $(SHARED_LIB_DIR)
endif

rebuild:
	@$(MAKE) clean
	@$(MAKE) all

.PHONY: test

ifeq ($(OS),Windows_NT)

$(TEST_BUILD_DIR)/%.exe: $(TEST_DIR)/%.c $(OBJECTS)
	@if not exist "$(TEST_BUILD_DIR)" mkdir "$(TEST_BUILD_DIR)"
	@echo [CC] $(notdir $<)
	@$(CC) $(CFLAGS) -o $@ $< $(OBJECTS) $(LDLIBS)

test: $(TEST_EXECUTABLES)
	@setlocal EnableDelayedExpansion & \
	set "failed=0" & \
	set "total=0" & \
	(for %%t in ($(TEST_EXECUTABLES)) do ( \
		set /a total+=1 >nul & \
		"%%t" || set /a failed+=1 >nul \
	)) & \
	set /a passed=total-failed & \
	echo. & \
	echo [SUMMARY] !passed!/!total! tests passed, !failed! failed & \
	if !failed! neq 0 echo [ERROR] Test suite failed & \
	echo. & \
	if !failed! neq 0 exit /b 1

else

$(TEST_BUILD_DIR)/%: $(TEST_DIR)/%.c $(OBJECTS)
	@mkdir -p $(TEST_BUILD_DIR)
	@echo [CC] $<
	@$(CC) $(CFLAGS) -o $@ $< $(OBJECTS) $(LDLIBS)

test: $(TEST_EXECUTABLES)
	@failed=0; \
	total=0; \
	for t in $(TEST_EXECUTABLES); do \
		name=$$(basename "$$t"); \
		total=$$((total + 1)); \
		if ! "./$$t" 2>/dev/null; then \
			failed=$$((failed + 1)); \
		fi; \
	done; \
	passed=$$((total - failed)); \
	echo; \
	echo [SUMMARY] $$passed / $$total tests passed, $$failed failed; \
	if [ $$failed -ne 0 ]; then \
		echo [ERROR] Test suite failed.; \
	fi; \
	test $$failed -eq 0

endif
