# Compiler and flags
CC      = gcc
CFLAGS  = -std=c17 -Wall -Wextra -pedantic -Iinclude

# Sources and objects
SRC     = $(wildcard src/*.c)
OBJ     = $(SRC:.c=.o)
TARGET  = reviews

# Default rule
all: $(TARGET)

# Build target
$(TARGET): $(OBJ)
	$(CC) $(CFLAGS) $(OBJ) -o $(TARGET)

# Run tests
test: all
	@cd tests && ./run_tests.sh

# Clean build artifacts
clean:
	rm -f $(OBJ) $(TARGET)
	@cd tests 2>/dev/null && rm -f *.tmp || true

# Phony targets (not real files)
.PHONY: all clean test
