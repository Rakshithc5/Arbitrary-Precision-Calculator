# Compiler
CC = gcc

# Target executable
TARGET = apc

# Source files
SRCS = main.c list.c validation.c helper.c arithmetic.c

# Object files
OBJS = $(SRCS:.c=.o)

# Compiler flags
CFLAGS = -g

# Default target
all: $(TARGET)

# Link object files
$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS)

# Compile source files
%.o: %.c apc.h
	$(CC) $(CFLAGS) -c $< -o $@

# Clean generated files
clean:
	rm -f $(OBJS) $(TARGET)

# Rebuild project
rebuild: clean all

# Run executable
run: $(TARGET)
	./$(TARGET)