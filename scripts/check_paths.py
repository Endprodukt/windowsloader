"""Looks for the building computer's folders in what is released: any C:\\Users\\<name>, this
repository's folder, VCPKG_ROOT, and vcpkg's build folders wherever they are.

  python scripts/check_paths.py [file, folder or .zip ...]     bin/Release by default

In a folder only the .exe and .dll are read (the logs and settings beside them are not released);
a .zip is read whole. Exit code 0 if no path is found, 1 if there is one (a library may bring its
own back when it is updated), 2 if a file cannot be read.
"""
import os
import re
import sys
import zipfile

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SEPARATOR = r'[\\/]{1,2}'


def own_folder(path):
    """A folder of this computer as it may be written: either slash, doubled or not."""
    parts = [re.escape(p) for p in re.split(r'[\\/]+', path) if p]
    return SEPARATOR.join(parts) if len(parts) > 1 else None


STARTS = [r'[A-Za-z]:' + SEPARATOR + 'Users' + SEPARATOR, r'/[A-Za-z]/Users/',
          'vcpkg' + SEPARATOR + '(?:blds|buildtrees)' + SEPARATOR, own_folder(ROOT),
          own_folder(os.environ.get('VCPKG_ROOT', ''))]
PATH = re.compile('(?:' + '|'.join(s for s in STARTS if s) + r')[^\0\r\n"<>|]{0,200}', re.I)


def paths_in(data):
    found = set()
    # The UTF-16 text may start at an odd byte
    for text in (data.decode('latin-1'), data.decode('utf-8', 'replace'), data.decode('utf-16-le', 'replace'),
                 data[1:].decode('utf-16-le', 'replace')):
        found |= {m.group() for m in PATH.finditer(text)}
    return found


def files(path):
    if os.path.isdir(path):
        for folder, _, names in os.walk(path):
            for name in sorted(names):
                if name.lower().endswith(('.exe', '.dll')):
                    with open(os.path.join(folder, name), 'rb') as f:
                        yield name, f.read()
    elif zipfile.is_zipfile(path):
        with zipfile.ZipFile(path) as z:
            for info in z.infolist():
                if not info.is_dir():
                    yield info.filename, z.read(info)
    else:
        with open(path, 'rb') as f:
            yield os.path.basename(path), f.read()


def main():
    sys.stdout.reconfigure(errors='backslashreplace')
    count = found = 0
    for path in sys.argv[1:] or [os.path.join(ROOT, 'bin', 'Release')]:
        try:
            for name, data in files(path):
                count += 1
                paths = paths_in(data)
                for p in sorted(paths):
                    print(f'{name}: {p}')
                found += len(paths)
        except (OSError, zipfile.BadZipFile) as e:
            print(e)
            return 2
    print(f'{count} files, {found} paths of the building computer')
    if not count:
        return 2
    return 1 if found else 0


if __name__ == '__main__':
    sys.exit(main())
