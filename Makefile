CC = gcc
CFLAGS = -O2 -Wall -Wextra -std=c11 -MMD -MP -Iinclude
LDFLAGS = -shared
LDLIBS =

SRC_DIR = csrc
SOURCES = $(SRC_DIR)/lu.c $(SRC_DIR)/qr.c $(SRC_DIR)/svd.c $(SRC_DIR)/bezier.c $(SRC_DIR)/interpolation.c $(SRC_DIR)/quadrature.c $(SRC_DIR)/ode.c
OBJECTS = $(SOURCES:.c=.o)
DEPS = $(OBJECTS:.o=.d)

-include $(DEPS)

ifeq ($(OS),Windows_NT)
# Windows
TARGET = numerical.dll
LDFLAGS += -shared

else
UNAME_S := $(shell uname -s)

ifeq ($(UNAME_S),Darwin)
# macOS
TARGET = libnumerical.dylib
CFLAGS += -fPIC
LDFLAGS += -dynamiclib
LDLIBS += -lm

else ifeq ($(UNAME_S),Linux)
# Linux
TARGET = libnumerical.so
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

$(SRC_DIR)/%.o: $(SRC_DIR)/%.c
	$(CC) $(CFLAGS) -c $< -o $@

ifeq ($(OS),Windows_NT)
clean:
	cmd.exe /C "del /Q $(subst /,\,$(OBJECTS) $(DEPS)) $(TARGET) 2>nul"
else
clean:
	rm -f $(OBJECTS) $(DEPS) $(TARGET)
endif

rebuild:
	$(MAKE) clean
	$(MAKE) all
