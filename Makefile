CC = gcc
CFLAGS = -std=c17 -Wall -Wextra -g
TARGET = analyzer
SRC = core/main.c

.PHONY: all run clean

all: $(TARGET)

$(TARGET): $(SRC) core/crash.h
	$(CC) $(CFLAGS) $(SRC) -o $(TARGET)

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET)
	