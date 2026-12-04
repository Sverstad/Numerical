CC = gcc
CFLAGS = -O2 -Wall -Wextra -std=c11 -MMD -MP -Iinclude -Iinternal
LDFLAGS = -shared
LDLIBS =

SRC_DIR = csrc
BUILD_DIR = build
SHARED_LIB_DIR = numerical/lib

SOURCES = $(SRC_DIR)/lu.c \
          $(SRC_DIR)/qr.c \
          $(SRC_DIR)/svd.c \
          $(SRC_DIR)/bezier.c \
          $(SRC_DIR)/interpolation.c \
          $(SRC_DIR)/quadrature.c \
          $(SRC_DIR)/ode.c \
					$(SRC_DIR)/derivatives.c \
					$(SRC_DIR)/extrapolation.c

OBJECTS = $(patsubst $(SRC_DIR)/%.c,$(BUILD_DIR)/%.o,$(SOURCES))
DEPS = $(OBJECTS:.o=.d)

-include $(DEPS)

ifeq ($(OS),Windows_NT)
# Windows
TARGET = $(SHARED_LIB_DIR)/numerical.dll
LDFLAGS += -shared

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

.PHONY: all clean rebuild

all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CC) $(LDFLAGS) -o $@ $^ $(LDLIBS)

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c
ifeq ($(OS),Windows_NT)
	if not exist "$(BUILD_DIR)" mkdir "$(BUILD_DIR)"
	if not exist "$(SHARED_LIB_DIR)" mkdir "$(SHARED_LIB_DIR)"
else
	mkdir -p $(BUILD_DIR)
	mkdir -p $(SHARED_LIB_DIR)
endif
	$(CC) $(CFLAGS) -c $< -o $@

ifeq ($(OS),Windows_NT)
clean:
	if exist "$(BUILD_DIR)" rmdir /S /Q "$(BUILD_DIR)"
	if exist "$(SHARED_LIB_DIR)" rmdir /S /Q "$(SHARED_LIB_DIR)"
else
clean:
	rm -rf $(BUILD_DIR)
	rm -rf $(SHARED_LIB_DIR)
endif

rebuild:
	$(MAKE) clean
	$(MAKE) all
