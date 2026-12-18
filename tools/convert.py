import argparse
import re
from pathlib import Path

# Matches stack trace frames extracted from GDB or AddressSanitizer logs
FRAME = re.compile(
    r'^\s*#(\d+)\s+(?:(0x[0-9a-fA-F]+)\s+)?(.*)$'
)

ASAN = re.compile(
    r'(?m)^==([0-9]+)==ERROR: AddressSanitizer:\s*([^\r\n]+)'
)

GDB = re.compile(
    r'received signal\s+(SIG[A-Z0-9]+)\b'
)

SOURCE = re.compile(
    r'\s+(\S+?):(\d+)(?::\d+)?(?:\s+\(.*\))?$'
)

# Cleans function names and removes unsupported characters
def clean_symbol(text):
    text = text.split('(', 1)[0].strip()
    text = re.sub(r'\s+', '_', text)

    if re.fullmatch(
        r'[A-Za-z0-9_.$:~?<>@-]{1,60}', text
    ):
        return text

    return '??'

# Extracts and validates the source filename and line number
def clean_source(path, number):
    name = re.split(r'[/\\]', path.strip())[-1]

    if not re.fullmatch(
        r'[A-Za-z0-9_.+-]{1,100}', name
    ):
        return ''

    if 0 < int(number) <= 2147483647:
        return f' at {name}:{number}'

    return ''

# Parses a single stack trace line and extracts its address and source location
def parse_frame(line, kind):
    match = FRAME.match(line)

    if not match:
        return None

    index, address, body = match.groups()

    body = body.strip()

    if body.startswith('in '):
        body = body[3:]

    location = ''

    if kind == 'gdb':
        body, sep, source = body.partition(' at ')

        if sep:
            path, colon, number = source.rpartition(':')

            if colon and number.isdecimal():
                location = clean_source(path, number)

        body = body.split(' from ', 1)[0]

    else:
        source = SOURCE.search(body)

        if source:
            location = clean_source(*source.groups())

            body = body[:source.start()]

    symbol = clean_symbol(body)

    return int(index), (
        f'{address or "0x0"} {symbol}{location}'
    )

# Extracts consecutive stack frames and validates their order
def extract_frames(text, kind):
    frames = []

    for line in text.splitlines():
        frame = parse_frame(line, kind)

        if frame is None:
            if frames:
                break

            continue

        index, body = frame

        if index != len(frames):
            if frames:
                break

            continue

        frames.append(f'#{index} {body}')

        if len(frames) == 100:
            break

    if not frames:
        raise ValueError('No stack frames found.')

    return frames

# Detects the crash report format and converts it into a unified report
def convert(text, app, asan_signal):
    match = ASAN.search(text)

    if match:
        pid, description = match.groups()

        description = description.lower()

        if 'double-free' in description:
            error = 'Double Free'

        elif 'heap-buffer-overflow' in description:
            error = 'Heap Buffer Overflow'

        elif 'use-after-free' in description:
            error = 'Use After Free'

        elif 'stack-overflow' in description:
            error = 'Stack Overflow'

        else:
            error = 'AddressSanitizer Error'

        signal = asan_signal or 'UNKNOWN'

        message = (
            f'AddressSanitizer detected {error}.'
        )

        frames = extract_frames(
            text[match.end():],
            'asan'
        )

    else:
        match = GDB.search(text)

        if not match:
            raise ValueError(
                'Unsupported crash log format.'
            )

        pid = None

        signal = match.group(1)

        errors = {
            'SIGSEGV': 'Segmentation Fault',
            'SIGFPE': 'Arithmetic Exception',
            'SIGABRT': 'Abnormal Termination'
        }

        error = errors.get(
            signal,
            'Process Signal'
        )

        message = f'GDB captured {signal}.'

        frames = extract_frames(
            text[match.end():],
            'gdb'
        )

    fields = [
        f'Application: {app}'
    ]

    if pid and 0 < int(pid) <= 2147483647:
        fields.append(f'PID: {pid}')

    fields += [
        f'Signal: {signal}',
        f'Error: {error}',
        f'Message: {message}',
        '',
        'Stack Trace:',
        *frames
    ]

    return '\n'.join(fields) + '\n'


def main():
    parser = argparse.ArgumentParser()

    parser.add_argument(
        'input',
        type=Path
    )

    parser.add_argument(
        '--app',
        required=True
    )

    parser.add_argument(
        '-o',
        '--output',
        type=Path,
        required=True
    )

    parser.add_argument(
        '--asan-signal',
        choices=['SIGABRT']
    )

    args = parser.parse_args()

    try:
        if not re.fullmatch(
            r'[A-Za-z0-9_.-]{1,60}',
            args.app
        ):
            raise ValueError(
                'Use a short application name, not a path.'
            )

        if args.input.resolve() == args.output.resolve():
            raise ValueError(
                'Input and output must be different files.'
            )

        text = args.input.read_text(
            encoding='utf-8',
            errors='replace'
        )

        result = convert(
            text,
            args.app,
            args.asan_signal
        )

        args.output.parent.mkdir(
            parents=True,
            exist_ok=True
        )

        args.output.write_text(
            result,
            encoding='utf-8'
        )

    except (OSError, ValueError) as exc:
        parser.exit(
            1,
            f'Error: {exc}\n'
        )

    print(f'Converted: {args.output}')


if __name__ == '__main__':
    main()
    