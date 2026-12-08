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
ifeq ($(OS),Windows_NT)
	@"$(MAKE)" -q $(TARGET) && echo [BUILD] Nothing to do (up to date). || "$(MAKE)" all
else
	@$(MAKE) -q $(TARGET) && echo "[BUILD] Nothing to do (up to date)." || $(MAKE) all
endif

all: $(TARGET)

$(TARGET): $(OBJECTS)
	@echo [LD] $(notdir $@)
	@$(CC) $(LDFLAGS) -o $@ $^ $(LDLIBS)
ifeq ($(OS),Windows_NT)
	@echo. && echo [BUILD] Successfully built target at $@
else
	@echo;
	@echo [BUILD] Successfully built target at $@
endif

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
	@if not exist "$(BUILD_DIR)" if not exist "$(SHARED_LIB_DIR)" echo [CLEAN] Nothing to remove.
	@if exist "$(BUILD_DIR)" (echo [CLEAN] Removing $(BUILD_DIR) & rmdir /S /Q "$(BUILD_DIR)")
	@if exist "$(SHARED_LIB_DIR)" (echo [CLEAN] Removing $(SHARED_LIB_DIR) & rmdir /S /Q "$(SHARED_LIB_DIR)")
else
clean:
	@if [ ! -d "$(BUILD_DIR)" ] && [ ! -d "$(SHARED_LIB_DIR)" ]; then \
		echo "[CLEAN] Nothing to remove."; \
	else \
		if [ -d "$(BUILD_DIR)" ]; then \
			echo "[CLEAN] Removing $(BUILD_DIR)"; \
			rm -rf "$(BUILD_DIR)"; \
		fi; \
		if [ -d "$(SHARED_LIB_DIR)" ]; then \
			echo "[CLEAN] Removing $(SHARED_LIB_DIR)"; \
			rm -rf "$(SHARED_LIB_DIR)"; \
		fi; \
	fi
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
	@echo. & echo [TEST] Running test suite... & echo.
	@setlocal EnableDelayedExpansion & \
	set "start=!TIME: =0!" & \
	set "start=!start:~0,2!!start:~3,2!!start:~6,2!!start:~9,2!" & \
	set /a start=1!start!-100000000 & \
	set "failed=0" & \
	set "total=0" & \
	set "assertions=0" & \
	set "failed_assertions=0" & \
	(for %%t in ($(TEST_EXECUTABLES)) do ( \
		set /a total+=1 >nul & \
		set "test_failed=0" & \
		for /f "delims=" %%L in ('call "%%t" --stats') do ( \
			set "line=%%L" & \
			if "!line:~0,7!"=="[STATS]" ( \
				for /f "tokens=2,3" %%a in ("!line!") do ( \
					set /a assertions+=%%a >nul & \
					set /a failed_assertions+=%%b >nul & \
					if %%b neq 0 set "test_failed=1" \
				) \
			) else ( \
				echo !line! \
			) \
		) & \
		if !test_failed! neq 0 set /a failed+=1 \
	)) & \
	set "end=!TIME: =0!" & \
	set "end=!end:~0,2!!end:~3,2!!end:~6,2!!end:~9,2!" & \
	set /a end=1!end!-100000000 & \
	set /a totaltime=end-start & \
	set /a seconds=totaltime/100 & \
	set /a centiseconds=totaltime%%100 & \
	set /a passed=total-failed & \
	set /a passed_assertions=assertions-failed_assertions & \
	echo ------------------------------------------------- & \
	echo [SUMMARY] !passed!/!total! tests passed, !failed! failed & \
	echo [SUMMARY] !passed_assertions!/!assertions! assertions passed, !failed_assertions! failed & \
	echo [TIME]    !seconds!.!centiseconds! seconds & \
	echo ------------------------------------------------- & \
	echo. & \
	if !failed! neq 0 ( \
		echo [ERROR] Test suite failed. & \
		echo. & \
		exit /b 1 \
	) else ( \
		echo [SUCCESS] All tests passed. \
	)

else

$(TEST_BUILD_DIR)/%: $(TEST_DIR)/%.c $(OBJECTS)
	@mkdir -p $(TEST_BUILD_DIR)
	@echo "[CC] $<"
	@$(CC) $(CFLAGS) -o $@ $< $(OBJECTS) $(LDLIBS)

test: $(TEST_EXECUTABLES)
	@echo
	@echo "[TEST] Running test suite..."
	@echo
	@start=$$(date +%s%N); \
	failed=0; \
	total=0; \
	assertions=0; \
	failed_assertions=0; \
	for t in $(TEST_EXECUTABLES); do \
		total=$$((total + 1)); \
		output=$$("$$t" --stats 2>&1); \
		status=$$?; \
		echo "$$output" | grep -v '^\[STATS\]'; \
		stats=$$(echo "$$output" | grep '^\[STATS\]'); \
		if [ -n "$$stats" ]; then \
			set -- $$stats; \
			assertions=$$((assertions + $$2)); \
			failed_assertions=$$((failed_assertions + $$3)); \
		fi; \
		if [ $$status -ne 0 ]; then \
			failed=$$((failed + 1)); \
		fi; \
	done; \
	end=$$(date +%s%N); \
	elapsed=$$(( (end - start) / 1000000 )); \
	seconds=$$((elapsed / 1000)); \
	milliseconds=$$((elapsed % 1000)); \
	passed=$$((total - failed)); \
	passed_assertions=$$((assertions - failed_assertions)); \
	echo -------------------------------------------------; \
	echo "[SUMMARY] $$passed/$$total tests passed, $$failed failed"; \
	echo "[SUMMARY] $$passed_assertions/$$assertions assertions passed, $$failed_assertions failed"; \
	echo "[TIME]    $${seconds}.$$(printf '%03d' $$milliseconds) seconds"; \
	echo -------------------------------------------------; \
	echo; \
	if [ $$failed -ne 0 ]; then \
		echo [ERROR] Test suite failed.; \
	else \
		echo [SUCCESS] All tests passed.; \
	fi; \
	echo; \
	test $$failed -eq 0

endif
