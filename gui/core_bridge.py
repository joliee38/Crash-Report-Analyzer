import json
import subprocess
from pathlib import Path


ROOT_DIR = Path(__file__).resolve().parent.parent
ANALYZER = ROOT_DIR / "analyzer"


class CoreError(Exception):
    pass


def run_core(arguments):

    if not ANALYZER.is_file():
        raise CoreError(
            "C analyzer not found.\n"
            "Open Ubuntu Terminal and run make."
        )

    try:

        result = subprocess.run(
            [str(ANALYZER), *arguments],
            cwd=ROOT_DIR,
            capture_output=True,
            text=True,
            encoding="utf-8",
            timeout=60
        )

        return result

    except subprocess.TimeoutExpired:

        raise CoreError(
            "The operation timed out."
        )

    except UnicodeError:

        raise CoreError(
            "The analyzer returned invalid UTF-8 data."
        )

    except OSError as error:

        raise CoreError(
            f"Unable to run analyzer:\n{error}"
        )


def parse_json(result):

    try:

        data = json.loads(result.stdout)

        if not isinstance(data, dict):
            raise ValueError("Expected a JSON object.")

        return data

    except ValueError:

        raise CoreError(
            "The analyzer did not return valid JSON.\n\n"
            + result.stderr.strip()
        )


def normalize_files(files):

    if not files:
        raise CoreError("Please select crash files first.")

    return [
        str(Path(file).resolve())
        for file in files
    ]


def analyze_files(files):

    result = run_core([
        "--json",
        *normalize_files(files)
    ])

    data = parse_json(result)

    if (
        not isinstance(data.get("crashes"), list)
        or not isinstance(data.get("skipped"), list)
    ):
        raise CoreError("Invalid analysis report format.")

    all_invalid = (
        result.returncode == 1
        and not data["crashes"]
        and bool(data["skipped"])
    )

    if result.returncode != 0 and not all_invalid:

        raise CoreError(
            result.stderr.strip()
            or "Crash analysis failed."
        )

    return data


def search_files(pattern, files):

    if not pattern.strip():

        raise CoreError(
            "Please enter a search keyword."
        )

    result = run_core([
        "--search-json",
        pattern,
        *normalize_files(files)
    ])

    data = parse_json(result)

    if (
        not isinstance(data.get("results"), list)
        or not isinstance(data.get("skipped"), list)
    ):
        raise CoreError("Invalid search result format.")

    partial_result = (
        result.returncode == 2
        and bool(data["skipped"])
        and len(data["skipped"]) < len(files)
    )

    if (
        result.returncode not in (0, 1)
        and not partial_result
    ):

        raise CoreError(
            result.stderr.strip()
            or "Search failed."
        )

    return data


def export_report(files, file_format, output_path):

    if file_format not in ("json", "csv", "txt"):

        raise CoreError(
            "Unsupported export format."
        )

    input_files = normalize_files(files)

    destination = Path(output_path).resolve()

    if str(destination) in input_files:
        raise CoreError(
            "Export cannot overwrite an input crash file."
        )

    result = run_core([
        f"--{file_format}",
        *input_files
    ])

    if result.returncode != 0:

        raise CoreError(
            result.stderr.strip()
            or "Report generation failed."
        )

    if file_format == "json":
        parse_json(result)

    try:

        destination.write_text(
            result.stdout,
            encoding="utf-8"
        )

    except OSError as error:

        raise CoreError(
            f"Unable to save report:\n{error}"
        )

    return destination