Crash Report Analyzer
System Programming Project — Observability, Security and Systems Utilities

A crash analysis and reporting utility implemented with a C core and a Python graphical user interface. It reads crash artifacts, extracts diagnostic information, identifies probable causes, compares stack traces, groups related crashes, and generates reports. An optional AI assistant provides additional explanations of selected crashes.
Features
- Analyze one or multiple crash report files.
- Extract application name, process ID (PID), timestamp, signal, error message and stack trace.
- Identify common crash causes and provide recommended troubleshooting steps using rule-based analysis.
- Detect exact duplicates and group similar crashes.
- Compare stack traces using LCS and Levenshtein distance.
- Search crash logs using the Knuth–Morris–Pratt algorithm.
- Recognize multiple error phrases using Aho–Corasick matching.
- Process multiple reports concurrently with POSIX threads.
- Skip invalid crash reports during batch analysis and display skipped files.
- View results, crash groups, diagnostic details and stack traces in a Python desktop GUI.
- Export structured reports in JSON, CSV and TXT through the analyzer; use the GUI's Export menu for available formats, including PDF when offered by the installed version.
- Ask the optional Gemini-powered AI assistant to explain a selected crash.
Technologies
Technology	Purpose
C	Crash parsing, diagnostic engine, algorithms and reporting
Python 3	Graphical interface, integration and AI assistant
Tkinter	Desktop interface
POSIX file I/O	Safe reading of crash artifacts
Pthreads	Concurrent crash processing
GCC and GNU Make	Compiling and building the C program
GDB and AddressSanitizer	Debugging and producing diagnostic test artifacts
JSON	Exchange of analysis results between C and Python
Gemini API	Optional AI-generated crash explanation
Git and GitHub	Version control and collaboration
Architecture
Crash reports (.log / supported text format)
                    |
                    v
             C analysis engine
    File reading -> Parsing -> Stack trace extraction
                    |
                    v
      Signal diagnosis and phrase matching
                    |
                    v
       Duplicate detection and grouping
       (FNV-1a and LCS; Levenshtein comparison)
                    |
                    v
        Structured reports / JSON output
                    |
                    v
          Python Tkinter interface
                    |
        Optional AI crash explanation
The Python GUI calls the compiled C executable and receives structured analysis results. The C engine performs the core analysis independently of the AI service. Internet access and an API key are needed only for the optional AI feature.
Algorithms
Algorithm	Application
Longest Common Subsequence (LCS)	Measures similarity between ordered stack-frame function sequences and supports grouping.
FNV-1a hashing	Generates crash fingerprints for efficient exact-duplicate lookup.
Knuth–Morris–Pratt (KMP)	Searches text patterns in crash logs without repeatedly scanning the same text.
Levenshtein distance	Computes the edits needed to transform one function sequence into another, providing a complementary similarity score.
Aho–Corasick	Searches multiple known error phrases in a single scan, supporting rule-based crash diagnosis.
LCS and Levenshtein provide complementary measures of similarity. The documented grouping design uses an LCS similarity threshold of 75% for crashes with matching applications and known signals; Levenshtein provides an additional comparison score. Hash fingerprints accelerate duplicate lookup; a matching hash alone is not proof that two crashes are identical. Pthreads provide concurrent processing rather than a crash-classification algorithm.
Project Structure
Crash-Report-Analyzer/
├── core/                   # C analysis engine and matching headers
│   ├── main.c
│   ├── crash.h
│   ├── file_reader.c
│   ├── parser.c
│   ├── stack_trace.c
│   ├── signal_analyzer.c
│   ├── similarity.c
│   ├── hash_table.c
│   ├── grouping.c
│   ├── thread_pool.c
│   ├── report.c
│   ├── kmp.c
│   ├── levenshtein.c
│   └── aho_corasick.c
├── gui/
│   ├── app.py              # Main application window and controls
│   ├── views.py            # Dashboard and detail views
│   ├── core_bridge.py      # Python-to-C communication
│   └── ai_agent.py         # Optional AI integration
├── samples/                # Example and converted crash reports
├── tests/                  # Test cases and crash demonstration programs
│   └── run_tests.sh
├── docs/                   # Project documentation
├── reports/                # Generated reports
├── Makefile                # Build and convenience commands
└── README.md
Most C modules also have corresponding .h header files. The tree highlights the main files rather than listing every file in the repository.
Installation and Setup
1. Set up the environment on Windows
The recommended development environment is Ubuntu running through Windows Subsystem for Linux (WSL).

If WSL is not installed, open PowerShell as Administrator and run:
wsl --install -d Ubuntu
Restart Windows if prompted, launch Ubuntu, and finish its initial account setup. Users already running Ubuntu can skip this step.

Install Visual Studio Code and the WSL extension if you want to edit the project in VS Code.
2. Install dependencies inside Ubuntu
Open the Ubuntu terminal and run:
sudo apt update
sudo apt install -y build-essential gdb git python3 python3-tk
Verify the tools:
gcc --version
make --version
python3 --version
python3 -m tkinter
The last command should open a small Tkinter test window. Close it before continuing. A working graphical display is required to launch Tkinter (for example, WSLg on Windows 11).
3. Clone the repository and open it
Copy the repository's HTTPS clone URL from GitHub's Code menu, and replace REPOSITORY_URL below with that URL:
cd ~
git clone REPOSITORY_URL
cd Crash-Report-Analyzer
code .
If you already have the project, simply open its directory instead of cloning it again.
4. Build the C engine
From the project root in the Ubuntu terminal:
make clean
make
This builds the analyzer executable.
5. Run the graphical interface
python3 gui/app.py
Run this command from the project root. Build the C engine first so the GUI can access it.
How to Use the Application
1. Click Open Files and select one or more supported crash reports.
2. Click Analyze to extract crash information, diagnose signals and group related crashes.
3. Select a crash from the results table to view its details and stack trace.
4. Open Crash Groups to inspect duplicate and similar crashes.
5. Use the search field to find a signal, function name or text pattern.
6. Open Skipped Files to review reports that could not be processed.
7. Click Export and select an available output format to save the results.
8. Optionally select a crash and click Explain with AI for further diagnostic guidance.
Command-Line Usage
The C engine can be used without the GUI. Run these commands from the project root:
# Analyze a single crash
./analyzer samples/crash_01.log

# Compare two stack traces
./analyzer --compare samples/crash_01.log samples/crash_02.log

# Group multiple crash reports
./analyzer --group samples/crash_*.log

# Search for a signal or function name
./analyzer --search SIGSEGV samples/crash_*.log

# Generate JSON output
./analyzer --json samples/crash_*.log
The Makefile also provides convenience targets documented in the project, such as make run, make compare, make group and make reports.
Supported Crash Report Format
The core parser expects a normalized text format. Example:
Application: calculator
PID: 1024
Timestamp: 2026-12-10 10:30:00
Signal: SIGSEGV
Error: Segmentation Fault
Message: Invalid memory access

Stack Trace:
#0 0x401120 calculate at calculator.c:25
#1 0x401150 process at calculator.c:40
#2 0x401180 main at calculator.c:60
The five built-in sample logs are test data, not a restriction on the files that can be analyzed. New crash reports can be added as long as their contents follow the supported format. Changing a file's extension alone does not make it compatible.

Raw debugger output, Windows Event Viewer records, binary crash dumps and language-specific tracebacks may need a converter before analysis. Unknown signals or missing stack traces reduce diagnostic and comparison accuracy. Preserve the original artifact separately and avoid inventing missing diagnostic information during conversion.
Optional AI Assistant Setup
The core analyzer and GUI do not require an API key for normal analysis. To enable Explain with AI, obtain a Gemini API key from Google AI Studio.

Close the GUI first. In the Ubuntu terminal at the project root, run:
read -rsp "Enter Gemini API Key: " AI_API_KEY; echo; export AI_API_KEY
Paste the key when prompted and press Enter. The key is intentionally hidden while it is being entered. Launch the GUI from the same terminal:
python3 gui/app.py
Select a crash, analyze it, and click Explain with AI.
- Never hard-code a real key in app.py, ai_agent.py or another tracked file.
- Never upload API keys to GitHub or include them in screenshots or reports.
- Revoke any key that has been exposed and create a replacement.
- AI assistance requires a working network connection, a valid key and an available API model/quota. Free-tier availability and limits depend on the provider.
- Remove sensitive information from crash artifacts before sending them to an external AI service. AI explanations are advisory and should be verified with logs, source code and debugging tools.
Testing
Build and run the supplied test script:
make clean && make
bash tests/run_tests.sh
Suggested manual checks:
- Analyze all five built-in sample crash reports.
- Compare identical and different stack traces.
- Search for SIGSEGV and a function name.
- Analyze a batch containing both valid and invalid files.
- Test empty files, missing files and invalid stack frames.
- Check report export and ensure the GUI results agree with the CLI.
- Add a newly collected, normalized crash report to verify that analysis is not limited to the built-in samples.
- Test the optional AI feature with a valid key and with no key configured.
Troubleshooting
Issue	Solution
analyzer missing	Run make from the project root.
Tkinter not installed	Install python3-tk inside Ubuntu and verify it using python3 -m tkinter.
No GUI window	Ensure the Ubuntu session has a working graphical display.
No files appear in Open Files	Navigate to the folder containing downloaded or saved logs; make sure the file type filter matches the extension.
Invalid crash report	Check the contents against the supported normalized text format.
Invalid API key	Confirm the configured Gemini key, replace it if exposed, and relaunch the GUI from the same terminal after exporting AI_API_KEY.
AI quota/model error	Check the API project's quota and whether the model configured in gui/ai_agent.py is accessible.
Limitations and Future Improvements
- Extend parser and converter support for additional operating-system crash formats and programming languages.
- Add more automated tests for missing fields, very large logs and diverse stack traces.
- Improve diagnostic rules and crash-grouping evaluation with larger real-world datasets.
- Add historical crash analytics and trend visualization.
- Support richer symbolication and diagnostic metadata where source files and debug symbols are available.
Conclusion
The Crash Report Analyzer combines systems programming, string-matching algorithms, dynamic programming, hashing and concurrent processing with a Python desktop interface. Its purpose is to make crash artifacts easier to understand, compare and investigate while reducing repetitive manual diagnostic work.

Developed as an academic System Programming project.
