# Compiler settings
CC = gcc
CFLAGS = -Wall -Wextra -O2
LIBS = -lm
TARGET = simulator
SRCS = main.c complements.c codes_and_errors.c memory_arch.c

# Build executable
all:
	$(CC) $(CFLAGS) $(SRCS) $(LIBS) -o $(TARGET)

# Build and run
run: all
	./$(TARGET)

# Remove compiled binary
clean:
	rm -f $(TARGET)
