#!/usr/bin/env python3
"""Verify each tracked C++ file cites its exact published version."""
import re
import subprocess
import sys
from pathlib import Path
from urllib.parse import quote

REPO = 'https://github.com/Lerham/ImL-competitive-programming-library'
HEADER = re.compile(rb'// Source: ' + re.escape(REPO.encode()) + rb'/blob/([0-9a-f]{40})/(.+)')


def git(*args):
    return subprocess.check_output(['git', *args], stderr=subprocess.DEVNULL)


def parts(data):
    return data.replace(b'\r\n', b'\n').partition(b'\n')


def body(data):
    first, sep, rest = parts(data)
    return rest if sep and first.startswith(b'// Source: ') else data.replace(b'\r\n', b'\n')


def check(path, data, show=git):
    first, sep, rest = parts(data)
    m = HEADER.fullmatch(first)
    if not sep or not m:
        return 'missing or malformed pinned Source on line 1'
    sha = m[1].decode('ascii')
    if m[2] != quote(path, safe='/').encode('ascii'):
        return 'Source path does not match this file'
    if rest.startswith(b'// Source: '):
        return 'duplicate Source header'
    try:
        if show('cat-file', '-t', sha).strip() != b'commit':
            return 'Source SHA is not a commit'
        show('merge-base', '--is-ancestor', sha, 'HEAD')
        linked = show('show', f'{sha}:{path}')
    except subprocess.CalledProcessError:
        return 'Source commit/path is missing or not in HEAD history (use a full checkout)'
    if rest != body(linked):
        return 'Source commit contains different code'
    return None


def main():
    paths = [p.decode('utf-8') for p in git('ls-files', '-z', '--', '*.cpp').split(b'\0') if p]
    if not paths:
        print('No tracked cpp files found', file=sys.stderr)
        return 1
    errors = []
    for path in paths:
        try:
            err = check(path, Path(path).read_bytes())
        except OSError as e:
            err = str(e)
        if err:
            errors.append(f'{path}: {err}')
    for err in errors:
        print(err, file=sys.stderr)
    print(f'{len(paths) - len(errors)}/{len(paths)} Source links valid')
    return bool(errors)


if __name__ == '__main__':
    raise SystemExit(main())
