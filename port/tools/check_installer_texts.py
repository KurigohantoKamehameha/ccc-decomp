#!/usr/bin/env python3
"""Lists what the installation can say that has no Japanese version in setup/texts.c, and what is there but never said."""
import os
import re
import sys

PORT = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..')
TEXT = r'"(?:[^"\\]|\\.)*"'
FILES = ('install/install.c', 'install/translation.c', 'modding/unpack.c', 'setup/setup.c', 'main.c')


def join(text):
    return ''.join(part[1:-1] for part in re.findall(TEXT, text))


def read(name):
    return open(os.path.join(PORT, name), encoding='utf-8').read()


def main():
    known = {join(first) for first in re.findall(r'\{((?:%s\s*)+),' % TEXT, read('setup/texts.c'))}
    said = set()
    for name in FILES:
        # What only goes into the log stays English.
        source = re.sub(r'Platform_Log\(%s\)' % TEXT, '', read(name))
        said |= {join(run) for run in re.findall(r'(?:%s\s*)+' % TEXT, source)}
    # Sentences and the texts of the pages. Names, paths and patterns are neither.
    missing = {text for text in said if text not in known and re.match(r'[A-Z][^%/]* [^%]*\.$', text)}
    source = read('setup/setup.c')
    shown = {join(text) for text in re.findall(r'(?:AddButton|AddRow|AddSwitch|DrawPage|AskForFile)\([^;"]*(%s)' % TEXT, source)}
    missing |= shown - known - {''}
    for text in sorted(missing):
        print('no Japanese version:', text)
    for text in sorted(known - said):
        print('never said:', text)
    return bool(missing or known - said)


sys.exit(main())
