#!/usr/bin/env bash

set -euo pipefail

cd "$(dirname "$0")/.."

python3 - <<'PY'
import json
import os
import re
import subprocess
import tempfile
from pathlib import Path

ROOT = Path.cwd()
ANALYZER = ROOT / os.getenv("ANALYZER", "analyzer")

samples = sorted(Path("samples").glob("crash_*.log"))
real_logs = sorted(Path("samples/real/converted").glob("*.log"))

passed = 0
failed = 0


def run(*args):
    return subprocess.run(
        [str(ANALYZER), *map(str, args)],
        capture_output=True,
        text=True,
        timeout=120
    )


def check(name, function):
    global passed, failed

    try:
        function()
        print(f"PASS: {name}", flush=True)
        passed += 1

    except Exception as error:
        print(f"FAIL: {name}: {error}", flush=True)
        failed += 1


def require(condition, message):
    if not condition:
        raise AssertionError(message)


def report(files, expected_code=0):

    result = run("--json", *files)

    require(
        result.returncode == expected_code,
        f"Exit code {result.returncode}: {result.stderr}"
    )

    return json.loads(result.stdout)


def test_groups():

    data = report(samples)

    require(data["total_crashes"] == 5, "Expected 5 crashes")
    require(data["total_groups"] == 3, "Expected 3 groups")
    require(data["exact_duplicates"] == 1, "Expected 1 duplicate")
    require(data["similar_crashes"] == 1, "Expected 1 similar crash")


def test_invalid():

    data = report([samples[0], "tests/invalid.log"])

    require(data["total_crashes"] == 1, "Expected 1 valid crash")
    require(data["skipped_count"] == 1, "Expected 1 skipped file")


def test_missing():

    data = report([samples[0], "tests/not_found.log"])

    require(data["total_crashes"] == 1, "Valid file was lost")
    require(data["skipped_count"] == 1, "Missing file not skipped")


def test_empty():

    data = report(["tests/empty.log"], expected_code=1)

    require(data["total_crashes"] == 0, "Empty file accepted")
    require(data["skipped_count"] == 1, "Empty file not skipped")


def test_search():

    result = run("--search-json", "SIGSEGV", *samples)

    require(result.returncode == 0, result.stderr)

    data = json.loads(result.stdout)

    require(data["matching_lines"] == 3, "Expected 3 matches")


def test_grep():

    result = run("--search", "SIGSEGV", *samples)

    expected = subprocess.run(
        ["grep", "-nHF", "--", "SIGSEGV", *map(str, samples)],
        capture_output=True,
        text=True,
        check=True
    )

    actual = [
        line for line in result.stdout.splitlines()
        if not line.startswith("Matching lines:")
    ]

    normalized = [
        line.replace(":Signal:", ": Signal:", 1)
        for line in expected.stdout.splitlines()
    ]

    require(actual == normalized, "KMP results differ from grep")


def test_no_match():

    result = run("--search-json", "XYZ123", *samples)

    require(result.returncode == 1, "Expected exit code 1")
    require(json.loads(result.stdout)["matching_lines"] == 0,
            "Unexpected match")


def test_empty_pattern():

    result = run("--search", "", *samples)

    require(result.returncode == 2, "Expected exit code 2")


def test_similarity(first, second, score):

    result = run("--compare", first, second)

    require(result.returncode == 0, result.stderr)

    for label in ("LCS Similarity", "Levenshtein Similarity"):

        pattern = rf"{label}\s*:\s*{re.escape(score)}%"

        require(
            re.search(pattern, result.stdout) is not None,
            f"Incorrect {label}"
        )


def test_diagnosis(filename, expected):

    result = run(filename)

    require(result.returncode == 0, result.stderr)

    require(expected in result.stdout, "Incorrect diagnosis")


def test_real_logs():

    require(len(real_logs) == 6, "Expected six converted logs")

    data = report(real_logs)

    require(data["total_crashes"] == 6, "Real crash analysis failed")
    require(data["skipped_count"] == 0, "Unexpected skipped files")


def test_sequential():

    parallel = run("--group", *samples)
    sequential = run("--group-sequential", *samples)

    require(parallel.returncode == 0, parallel.stderr)
    require(sequential.returncode == 0, sequential.stderr)

    pattern = r"(Total Crashes|Total Groups|Exact Duplicates|Similar Crashes)\s*:\s*(\d+)"

    first = dict(re.findall(pattern, parallel.stdout))
    second = dict(re.findall(pattern, sequential.stdout))

    require(len(first) == 4, "Missing grouping totals")
    require(first == second, "Grouping results differ")


def test_exports():

    for file_format in ("json", "csv", "txt"):

        result = run(f"--{file_format}", *samples)

        require(result.returncode == 0, result.stderr)
        require(bool(result.stdout.strip()), "Empty export")

        if file_format == "json":
            json.loads(result.stdout)


def test_no_stack():

    result = run("--compare", samples[0], "tests/unknown.log")

    require(result.returncode == 0, result.stderr)
    require("Unavailable" in result.stdout,
            "Missing stack trace was not handled")


def test_limit():

    data = report([samples[0]] * 256)

    require(data["total_crashes"] == 256, "256 files not accepted")


def test_over_limit():

    result = run("--json", *([samples[0]] * 257))

    require(result.returncode == 1, "257 files not rejected")


def test_binary():

    with tempfile.TemporaryDirectory() as directory:

        path = Path(directory) / "binary.log"

        path.write_bytes(
            samples[0].read_bytes() + b"\x00\xff\x80\x01"
        )

        data = report([path], expected_code=1)

        require(data["skipped_count"] == 1, "Binary file accepted")


def test_oversized():

    with tempfile.TemporaryDirectory() as directory:

        path = Path(directory) / "oversized.log"

        with path.open("wb") as file:

            file.write(samples[0].read_bytes())

            for _ in range(64):
                file.write(b"A" * (1024 * 1024))

        data = report([path], expected_code=1)

        require(data["skipped_count"] == 1, "Oversized file accepted")


print("\n====================================")
print("    CRASH ANALYZER AUTOMATED TESTS")
print("====================================\n")

check("Group samples: 3 groups, 1 duplicate", test_groups)
check("Invalid file is skipped", test_invalid)
check("Missing file is skipped", test_missing)
check("Empty file is rejected", test_empty)
check("KMP finds 3 matching lines", test_search)
check("KMP matches grep", test_grep)
check("KMP no matching results", test_no_match)
check("KMP rejects empty pattern", test_empty_pattern)

check(
    "Similar crashes: 75%",
    lambda: test_similarity(samples[0], samples[1], "75.00")
)

check(
    "Identical crashes: 100%",
    lambda: test_similarity(samples[0], samples[4], "100.00")
)

check(
    "Different crashes: 33.33%",
    lambda: test_similarity(samples[0], samples[2], "33.33")
)

check(
    "Aho-Corasick: Double Free",
    lambda: test_diagnosis(
        "samples/crash_04.log",
        "Memory may have been freed twice."
    )
)

check(
    "Aho-Corasick: Null Pointer",
    lambda: test_diagnosis(
        "tests/null_pointer.log",
        "Possible null pointer dereference."
    )
)

check(
    "Aho-Corasick: Out of Memory",
    lambda: test_diagnosis(
        "tests/out_of_memory.log",
        "The application may have exhausted available memory."
    )
)

check("Six real crash logs", test_real_logs)
check("Sequential and parallel grouping", test_sequential)
check("JSON, CSV and TXT exports", test_exports)
check("Missing stack trace", test_no_stack)
check("256 files accepted", test_limit)
check("257 files rejected", test_over_limit)
check("Binary file rejected", test_binary)
check("Oversized file rejected", test_oversized)

print("\n====================================")
print(f"Passed: {passed}")
print(f"Failed: {failed}")
print(f"Total:  {passed + failed}")
print("====================================")

if failed:
    print("Some tests failed.")
    raise SystemExit(1)

print("All tests passed.")
PY