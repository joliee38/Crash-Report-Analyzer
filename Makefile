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
      core/thread_pool.c \
      core/report.c

HEADERS = core/crash.h \
          core/file_reader.h \
          core/parser.h \
          core/signal_analyzer.h \
          core/stack_trace.h \
          core/similarity.h \
          core/hash_table.h \
          core/grouping.h \
          core/thread_pool.h \
          core/report.h

.PHONY: all run compare group sequential reports clean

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

reports: $(TARGET)
	mkdir -p reports
	./$(TARGET) --json samples/crash_*.log > reports/crash_report.json
	./$(TARGET) --csv samples/crash_*.log > reports/crash_report.csv
	./$(TARGET) --txt samples/crash_*.log > reports/crash_report.txt

clean:
	rm -f $(TARGET)