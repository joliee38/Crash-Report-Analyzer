CC = gcc
CFLAGS = -std=c17 -Wall -Wextra -g
TARGET = analyzer

SRC = core/main.c \
      core/file_reader.c \
      core/parser.c \
      core/signal_analyzer.c

HEADERS = core/crash.h \
          core/file_reader.h \
          core/parser.h \
          core/signal_analyzer.h

.PHONY: all run clean

all: $(TARGET)

$(TARGET): $(SRC) $(HEADERS)
	$(CC) $(CFLAGS) $(SRC) -o $(TARGET)

run: $(TARGET)
	./$(TARGET) samples/crash_01.log

clean:
	rm -f $(TARGET)