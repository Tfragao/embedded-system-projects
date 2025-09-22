# Variables
CC = gcc
CFLAGS = -Wall -Wextra -g 
TARGET = ../build/myprogram
OBJ = utilities.o 

# Default target to build everything
all: $(TARGET) 

# Link step: combine all object files into executable
$(TARGET) : $(OBJ)
	$(CC) $(CFLAGS) $(OBJ) -o $(TARGET)

# Compile steps : create .o object files from .c source files
utilities.o : utilities.c
	$(CC) $(CFLAGS) -c utilities.c 

# clean step: remove compiled files
clean: 
	rm -f $(TARGET) $(OBJ)