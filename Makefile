CC = gcc
CFLAGS = -std=c17 -Wall -Wextra -g -pthread
TARGET = analyzer

SRC = core/main.c \
      core/file_reader.c \
      core/parser.c \
      core/signal_analyzer.c \
      core/stack_trace.c \
      core/similarity.c \
      core/hash_table.c \
      core/grouping.c \
      core/thread_pool.c

HEADERS = core/crash.h \
          core/file_reader.h \
          core/parser.h \
          core/signal_analyzer.h \
          core/stack_trace.h \
          core/similarity.h \
          core/hash_table.h \
          core/grouping.h \
          core/thread_pool.h

.PHONY: all run compare group sequential clean

all: $(TARGET)

$(TARGET): $(SRC) $(HEADERS)
	$(CC) $(CFLAGS) $(SRC) -o $(TARGET)

run: $(TARGET)
	./$(TARGET) samples/crash_01.log

compare: $(TARGET)
	./$(TARGET) --compare samples/crash_01.log samples/crash_02.log

group: $(TARGET)
	./$(TARGET) --group samples/crash_*.log

sequential: $(TARGET)
	./$(TARGET) --group-sequential samples/crash_*.log

clean:
	rm -f $(TARGET)