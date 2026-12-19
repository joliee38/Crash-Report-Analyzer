# Compiler and compiler flags
CC = gcc
CFLAGS = -std=c17 -Wall -Wextra -g -pthread
TARGET = analyzer

# Source files
SRC = core/main.c \
      core/file_reader.c \
      core/parser.c \
      core/signal_analyzer.c \
      core/stack_trace.c \
      core/similarity.c \
      core/hash_table.c \
      core/grouping.c \
      core/thread_pool.c \
      core/report.c \
      core/kmp.c \
      core/levenshtein.c \
      core/aho_corasick.c

# Header files
HEADERS = core/crash.h \
          core/file_reader.h \
          core/parser.h \
          core/signal_analyzer.h \
          core/stack_trace.h \
          core/similarity.h \
          core/hash_table.h \
          core/grouping.h \
          core/thread_pool.h \
          core/report.h \
          core/kmp.h \
          core/levenshtein.h \
          core/aho_corasick.h

# Default target
.PHONY: all run compare group sequential reports search clean
all: $(TARGET)

# Compile the project
$(TARGET): $(SRC) $(HEADERS)
	$(CC) $(CFLAGS) $(SRC) -o $(TARGET)

# Run a single crash report
run: $(TARGET)
	./$(TARGET) samples/crash_01.log

# Compare two crash reports
compare: $(TARGET)
	./$(TARGET) --compare samples/crash_01.log samples/crash_02.log
	
# Group crash reports using multiple threads
group: $(TARGET)
	./$(TARGET) --group samples/crash_*.log

# Group crash reports sequentially
sequential: $(TARGET)
	./$(TARGET) --group-sequential samples/crash_*.log

# Search for a specific pattern
search: $(TARGET)
	./$(TARGET) --search "SIGSEGV" samples/crash_*.log

# Generate JSON, CSV, and TXT reports
reports: $(TARGET)
	mkdir -p reports
	./$(TARGET) --json samples/crash_*.log > reports/crash_report.json
	./$(TARGET) --csv samples/crash_*.log > reports/crash_report.csv
	./$(TARGET) --txt samples/crash_*.log > reports/crash_report.txt

# Remove the compiled executable
clean:
	rm -f $(TARGET)

# Test and sanitizer targets
.PHONY: test sanitize

# Run project tests
test: $(TARGET)
	bash tests/run_tests.sh

# Compile and run tests with sanitizers
sanitize:
	$(CC) $(CFLAGS) -O1 -fsanitize=address,undefined -fno-omit-frame-pointer $(SRC) -o analyzer_sanitized
	ASAN_OPTIONS=detect_leaks=1:halt_on_error=1 UBSAN_OPTIONS=halt_on_error=1 ANALYZER=analyzer_sanitized bash tests/run_tests.sh
