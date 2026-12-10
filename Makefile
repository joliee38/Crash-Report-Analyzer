CC = gcc
CFLAGS = -std=c17 -Wall -Wextra -g
TARGET = analyzer

SRC = core/main.c \
      core/file_reader.c \
      core/parser.c \
      core/signal_analyzer.c \
      core/stack_trace.c \
      core/similarity.c

HEADERS = core/crash.h \
          core/file_reader.h \
          core/parser.h \
          core/signal_analyzer.h \
          core/stack_trace.h \
          core/similarity.h

.PHONY: all run compare clean

all: $(TARGET)

$(TARGET): $(SRC) $(HEADERS)
	$(CC) $(CFLAGS) $(SRC) -o $(TARGET)

run: $(TARGET)
	./$(TARGET) samples/crash_01.log

compare: $(TARGET)
	./$(TARGET) --compare samples/crash_01.log samples/crash_02.log

clean:
	rm -f $(TARGET)