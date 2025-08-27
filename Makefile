# Compiler and flags
CC = gcc
CFLAGS = -Wall -g

# Source files
SRC = main.c contact.c utils.c
OBJ = $(SRC:.c=.o)

# Executable name
TARGET = cms

# Build target
$(TARGET): $(OBJ)
	$(CC) $(CFLAGS) -o $@ $^

# Clean target
clean:
	del *.o *.exe
