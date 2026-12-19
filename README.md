# Crash Report Analyzer

### System Programming Project — Project No. 48

**Egyptian Chinese University (ECU)**

**Category:** Observability, Security, and Systems Utilities  
**Difficulty Level:** Very Advanced  
**Core Language:** C  
**GUI Language:** Python  

---

## 1. Project Overview

Crash Report Analyzer is a system programming tool designed to analyze crash reports, identify probable causes, extract stack traces, detect duplicate crashes, and group similar failures.

The project combines a C-based analysis engine with a Python graphical user interface to provide an efficient and user-friendly crash analysis experience.

It also integrates an optional AI assistant to provide additional explanations and troubleshooting recommendations.

---

## 2. Project Objectives

- Automate crash report analysis.
- Identify probable causes of software crashes.
- Extract and analyze stack traces.
- Detect exact duplicate crashes.
- Group similar crashes using similarity algorithms.
- Improve processing efficiency using multithreading.
- Provide a user-friendly graphical interface.
- Generate structured analysis reports.
- Provide AI-assisted crash explanations.
- Reduce manual debugging effort.

---

## 3. Main Features

### Crash Report Parsing

Extracts diagnostic information from crash reports, including:

- Application Name
- Process ID (PID)
- Timestamp
- Signal
- Error Type
- Error Message
- Stack Trace
- Function Names
- Memory Addresses
- Source Files
- Line Numbers

### Signal Analysis

Identifies common system signals and provides probable causes and recommendations.

| Signal | Description |
|--------|-------------|
| SIGSEGV | Segmentation Fault |
| SIGFPE | Arithmetic Exception |
| SIGABRT | Process Aborted |
| SIGBUS | Bus Error |
| SIGILL | Illegal Instruction |
| SIGTERM | Termination Request |
| SIGKILL | Forced Termination |
| SIGINT | Interrupt Signal |

### Duplicate Detection

Identifies repeated crash reports using hashing and crash fingerprints.

### Similarity Analysis

Compares stack traces and identifies crashes that may share a common underlying cause.

### Multithreading

Processes multiple crash reports concurrently using POSIX Threads.

### Search Engine

Allows users to search crash reports using signal names, function names, and text patterns.

### Invalid File Handling

Detects invalid or unsupported files and skips them during batch processing while continuing to analyze valid reports.

### Report Export

Supports structured report generation.

- JSON
- CSV
- TXT

### AI Integration

Provides optional AI-generated explanations using the Gemini API.

The AI assistant can provide:

- Likely crash causes
- Technical explanations
- Debugging recommendations
- Suggested solutions

---

## 4. Algorithms Used

The project implements five main algorithms.

| Algorithm | Purpose |
|-----------|---------|
| Longest Common Subsequence (LCS) | Stack trace similarity and grouping |
| FNV-1a Hashing | Exact duplicate detection |
| Knuth-Morris-Pratt (KMP) | Efficient text searching |
| Levenshtein Distance | Measuring differences between stack traces |
| Aho-Corasick | Multiple error-pattern matching |

### 4.1 Longest Common Subsequence (LCS)

LCS compares two sequences of function names while preserving their relative order.

It is used to calculate stack trace similarity and group related crashes.

**Similarity Formula**

```text
Similarity = (LCS Length / Maximum Trace Length) × 100
```

Example:

```text
Crash A: parse → load → main
Crash B: parse → validate → load → main

LCS Length = 3
Maximum Length = 4

Similarity = 75%
```

The documented similarity threshold is 75% for eligible crashes with matching applications and known signals.

### 4.2 FNV-1a Hashing

FNV-1a generates a fingerprint for each crash report.

The fingerprint helps identify duplicate candidates efficiently using:

- Application Name
- Signal
- Function Sequence

### 4.3 Knuth-Morris-Pratt (KMP)

KMP performs efficient text pattern searching.

It uses a Longest Proper Prefix which is also Suffix (LPS) table to avoid unnecessary comparisons.

Applications include searching for:

- Signals
- Function names
- Error messages
- Keywords

### 4.4 Levenshtein Distance

Levenshtein Distance calculates the minimum number of operations required to transform one stack trace into another.

Supported operations:

- Insertion
- Deletion
- Substitution

**Similarity Formula**

```text
Similarity = (1 - Distance / Maximum Length) × 100
```

### 4.5 Aho-Corasick

Aho-Corasick detects multiple error patterns during a single scan of the input text.

Example patterns include:

- Double Free
- Use After Free
- Heap Buffer Overflow
- Stack Overflow

It improves the efficiency of rule-based crash diagnosis.

---

## 5. Algorithm Complexity

| Algorithm | Time Complexity |
|-----------|-----------------|
| LCS | O(n × m) |
| FNV-1a | O(n) |
| KMP | O(n + m) |
| Levenshtein Distance | O(n × m) |
| Aho-Corasick | O(n + z) search time after construction |

Where:

- n represents the input length.
- m represents the second sequence or pattern length.
- z represents the number of detected matches.

---

## 6. Technologies and Tools

| Technology | Usage |
|------------|-------|
| C | Core analysis engine |
| Python | Graphical user interface |
| Tkinter | Desktop GUI development |
| GCC | C compilation |
| GNU Make | Build automation |
| POSIX Threads | Multithreading |
| POSIX File I/O | File processing |
| GDB | Debugging |
| AddressSanitizer | Memory error detection |
| JSON | Data exchange |
| Gemini API | AI integration |
| Ubuntu | Development environment |
| WSL | Linux environment on Windows |
| VS Code | Source code editor |
| Git | Version control |
| GitHub | Collaboration and repository management |

---

## 7. System Architecture

```text
             Crash Report Files
                     |
                     v
              File Reader
                     |
                     v
              Crash Parser
                     |
                     v
          Stack Trace Extraction
                     |
                     v
            Signal Analysis
                     |
                     v
          Error Pattern Matching
                     |
                     v
        Duplicate & Similarity Analysis
                     |
                     v
              Crash Grouping
                     |
                     v
              JSON Results
                     |
                     v
             Python GUI
               /     \
              /       \
       Report Export   AI Assistant
```

The C engine handles crash analysis, while the Python interface manages user interaction and visualization.

Both components communicate through structured JSON output.

---

## 8. Project Structure

```text
Crash-Report-Analyzer/
│
├── core/
│   ├── main.c
│   ├── crash.h
│   ├── file_reader.c
│   ├── file_reader.h
│   ├── parser.c
│   ├── parser.h
│   ├── stack_trace.c
│   ├── stack_trace.h
│   ├── signal_analyzer.c
│   ├── signal_analyzer.h
│   ├── similarity.c
│   ├── similarity.h
│   ├── hash_table.c
│   ├── hash_table.h
│   ├── grouping.c
│   ├── grouping.h
│   ├── thread_pool.c
│   ├── thread_pool.h
│   ├── report.c
│   ├── report.h
│   ├── kmp.c
│   ├── kmp.h
│   ├── levenshtein.c
│   ├── levenshtein.h
│   ├── aho_corasick.c
│   └── aho_corasick.h
│
├── gui/
│   ├── app.py
│   ├── views.py
│   ├── core_bridge.py
│   └── ai_agent.py
│
├── samples/
│   ├── crash_01.log
│   ├── crash_02.log
│   ├── crash_03.log
│   ├── crash_04.log
│   ├── crash_05.log
│   ├── mock/
│   ├── real/
│   └── new_crashes/
│
├── tests/
│   ├── crash_programs/
│   ├── gui_test/
│   └── run_tests.sh
│
├── reports/
├── docs/
├── Makefile
└── README.md
```

The structure above highlights the main project components.

---

## 9. Installation and Environment Setup

### Step 1: Install WSL and Ubuntu

Open Windows PowerShell as Administrator and run:

```powershell
wsl --install -d Ubuntu
```

Restart the computer if required.

Open Ubuntu and complete the initial username and password setup.

### Step 2: Install Visual Studio Code

Download and install Visual Studio Code.

Recommended extensions:

- WSL
- C/C++
- Python

### Step 3: Install Required Dependencies

Open the Ubuntu terminal and run:

```bash
sudo apt update
```

```bash
sudo apt install -y build-essential gcc make gdb git python3 python3-pip python3-tk
```

### Step 4: Verify Installation

```bash
gcc --version
make --version
gdb --version
python3 --version
git --version
```

Verify Tkinter:

```bash
python3 -m tkinter
```

A small graphical window should appear.

### Step 5: Clone the Repository

Replace REPOSITORY_URL with the GitHub repository HTTPS URL.

```bash
git clone REPOSITORY_URL
```

```bash
cd Crash-Report-Analyzer
```

Open the project in VS Code:

```bash
code .
```

### Step 6: Build the Project

```bash
make clean
make
```

This generates the analyzer executable.

---

## 10. Running the Project

### Run the Graphical User Interface

```bash
python3 gui/app.py
```

### Analyze a Single Crash

```bash
./analyzer samples/crash_01.log
```

### Compare Two Crashes

```bash
./analyzer --compare samples/crash_01.log samples/crash_02.log
```

### Group Multiple Crashes

```bash
./analyzer --group samples/crash_*.log
```

### Search Crash Reports

```bash
./analyzer --search SIGSEGV samples/crash_*.log
```

### Generate JSON Output

```bash
./analyzer --json samples/crash_*.log
```

### Generate Reports

```bash
make reports
```

---

## 11. Graphical User Interface

The GUI provides an interactive dashboard containing:

- Total Crashes
- Crash Groups
- Exact Duplicates
- Similar Crashes
- Skipped Files
- Crash Details
- Stack Trace
- Search Results
- AI Explanation

### How to Use

1. Launch the application.
2. Click Open Files.
3. Select one or multiple crash reports.
4. Click Analyze.
5. Select a crash from the results table.
6. Review the crash details and stack trace.
7. Navigate to Crash Groups.
8. Review Skipped Files.
9. Use Search to locate specific patterns.
10. Click Export to save the results.
11. Click Explain with AI for additional assistance.

---

## 12. Supported Input Format

The analyzer accepts crash reports following the supported normalized text format.

Example crash report:

```text
Application: Calculator
PID: 1024
Timestamp: 2026-12-10 10:30:00
Signal: SIGSEGV
Error: Segmentation Fault
Message: Invalid memory access

Stack Trace:
#0 0x401120 calculate at calculator.c:25
#1 0x401150 process at calculator.c:40
#2 0x401180 main at calculator.c:60
```

Users can add new crash reports beyond the five provided samples.

Additional reports can be stored inside:

```text
samples/new_crashes/
```

Raw operating system logs, binary crash dumps and unsupported formats may require conversion before analysis.

---

## 13. AI Assistant Configuration

The project includes an optional Gemini-powered AI assistant.

### Step 1: Generate an API Key

Visit:

https://aistudio.google.com/apikey

Create a new API key.

### Step 2: Configure the API Key

Open the Ubuntu terminal and run:

```bash
read -rsp "Enter Gemini API Key: " AI_API_KEY; echo; export AI_API_KEY
```

Paste the API key and press Enter.

The key will remain hidden during input.

### Step 3: Launch the Application

Run the following command in the same terminal:

```bash
python3 gui/app.py
```

### Step 4: Use the AI Assistant

1. Open a crash report.
2. Click Analyze.
3. Select a crash.
4. Click Explain with AI.
5. Review the diagnostic information before sending it.
6. Read the generated explanation.

### Security Notes

- Never upload API keys to GitHub.
- Never hard-code API keys inside source files.
- Never share API keys in screenshots.
- Revoke exposed API keys immediately.
- Remove sensitive information before sending crash data to external services.
- AI-generated explanations should be verified through debugging.

The core analyzer remains functional without an API key.

---

## 14. System Programming Concepts

The project demonstrates several system programming concepts:

- File Handling
- POSIX System Calls
- Dynamic Memory Management
- Pointers
- Structures
- String Processing
- Multithreading
- Thread Pools
- Signal Analysis
- Stack Trace Analysis
- Hash Tables
- Dynamic Programming
- Process Management
- Inter-Process Communication
- Error Handling
- Memory Debugging

---

## 15. Testing

### Run Automated Tests

```bash
make clean
make
bash tests/run_tests.sh
```

### Testing Scenarios

| Test Case | Expected Behavior |
|-----------|-------------------|
| Valid crash report | Successful analysis |
| Empty file | File rejected or skipped |
| Invalid crash report | File rejected or skipped |
| Duplicate crashes | Duplicate detection |
| Similar crashes | Similarity calculation |
| Multiple files | Batch processing |
| Unknown signal | Appropriate fallback handling |
| Missing stack trace | Limited diagnostic information |
| Search keyword | Matching results displayed |
| Report export | Report generated successfully |
| Missing API key | Core analysis remains available |
| New supported crash report | Successful parsing and analysis |

### Memory Debugging

The project uses debugging tools such as:

- GDB
- AddressSanitizer

These tools help investigate memory errors and validate crash behavior.

---

## 16. Advantages

- Automated crash analysis.
- Efficient duplicate detection.
- Concurrent file processing.
- Multiple similarity algorithms.
- Interactive graphical interface.
- Structured report generation.
- Optional AI-powered assistance.
- Modular architecture.
- Separation between the C engine and Python GUI.
- Support for additional compatible crash reports.

---

## 17. Limitations

- Input files must follow a supported format.
- Raw crash dumps may require additional converters.
- Missing stack frames can reduce similarity accuracy.
- Rule-based diagnosis provides probable causes.
- AI functionality requires internet access and a valid API key.
- Similar crashes do not necessarily share the same root cause.

---

## 18. Future Improvements

- Support additional crash report formats.
- Direct Windows Event Viewer integration.
- Linux Core Dump analysis.
- Java, Python and Node.js crash parsers.
- Real-time crash monitoring.
- Machine learning-based crash classification.
- Historical crash analytics.
- Database integration.
- Advanced data visualization.
- Offline AI assistance.
- Cross-platform desktop support.

---


## 19. Conclusion

Crash Report Analyzer demonstrates the practical application of system programming concepts, advanced algorithms, concurrent processing, and artificial intelligence integration.

By combining a C-based analysis engine with a Python graphical user interface, the project provides a comprehensive approach to crash detection, diagnosis, comparison, grouping, and reporting.

The system helps developers understand software failures, reduce repetitive debugging tasks, and improve software reliability.

---

**System Programming Project**

**Project No. 48 — Crash Report Analyzer**

**Academic Year 2026–2027**
