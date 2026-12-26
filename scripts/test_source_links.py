"""Test Source link validation with mock Git objects and paths."""
import subprocess
import unittest
from urllib.parse import quote

from check_source_links import REPO, check

PATH = 'Graph Theory/日本語.cpp'
SHA = 'a' * 40
HEADER = f'// Source: {REPO}/blob/{SHA}/{quote(PATH, safe="/")}\n'.encode()
CODE = b'int main() {}\n'


def fake(payload=CODE, fail=None, kind=b'commit\n'):
    def run(*args):
        if args[0] == fail:
            raise subprocess.CalledProcessError(1, args)
        if args[0] == 'cat-file':
            return kind
        if args[0] == 'merge-base':
            return b''
        assert args == ('show', SHA + ':' + PATH)
        return payload
    return run


class SourceLinksTest(unittest.TestCase):
    def test_valid(self):
        cases = [
            ('source absent from older commit', HEADER + CODE, fake()),
            ('source present', HEADER + CODE, fake(HEADER + CODE)),
            ('CRLF', (HEADER + CODE).replace(b'\n', b'\r\n'), fake(CODE.replace(b'\n', b'\r\n'))),
        ]
        for name, data, show in cases:
            with self.subTest(name=name):
                self.assertIsNone(check(PATH, data, show))

    def test_invalid(self):
        cases = [
            ('wrong path', HEADER.replace(quote(PATH, safe='/').encode(), b'other.cpp') + CODE, fake(), 'Source path'),
            ('wrong case', HEADER.replace(b'Graph%20Theory', b'graph%20Theory') + CODE, fake(), 'Source path'),
            ('fake repository', HEADER.replace(REPO.encode(), b'https://github.com/Lerham/other') + CODE, fake(), 'missing'),
            ('mutable ref', HEADER.replace(SHA.encode(), b'main') + CODE, fake(), 'missing'),
            ('missing', CODE, fake(), 'missing'),
            ('later header', b'\n' + HEADER + CODE, fake(), 'missing'),
            ('BOM', b'\xef\xbb\xbf' + HEADER + CODE, fake(), 'missing'),
            ('duplicate', HEADER + HEADER + CODE, fake(), 'duplicate'),
            ('bad sha', HEADER.replace(SHA.encode(), b'z' * 40) + CODE, fake(), 'missing'),
            ('unavailable sha', HEADER + CODE, fake(fail='cat-file'), 'Source commit/path'),
            ('not commit', HEADER + CODE, fake(kind=b'blob\n'), 'Source SHA'),
            ('not ancestor', HEADER + CODE, fake(fail='merge-base'), 'Source commit/path'),
            ('missing path', HEADER + CODE, fake(fail='show'), 'Source commit/path'),
            ('different code', HEADER + CODE, fake(b'int x;\n'), 'Source commit contains different'),
            ('missing final newline', HEADER + CODE.rstrip(b'\n'), fake(), 'Source commit contains different'),
        ]
        for name, data, show, expected in cases:
            with self.subTest(name=name):
                result = check(PATH, data, show)
                self.assertIsNotNone(result)
                self.assertTrue(result.startswith(expected), result)


if __name__ == '__main__':
    unittest.main()
