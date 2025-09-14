# Compiler and flags
CC = gcc
CFLAGS = -Wall -g

# Target executable name
TARGET = led_control

# Default rule to build the executable
$(TARGET): led_control.c
	$(CC) $(CFLAGS) -o $(TARGET) led_control.c

# Clean rule to remove generated files
clean:
	rm -f $(TARGET)

# Mark phony targets (not files)
.PHONY: clean