CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -g -O0

TARGET = gestor
SRC = main.c tarea.c database.c
OBJ = $(SRC:.c=.o)
SQLITE_FLAGS = $(shell pkg-config --cflags --libs sqlite3)

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJ) $(SQLITE_FLAGS)


%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	del /Q *.o $(TARGET).exe 2>nul