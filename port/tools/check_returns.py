"""Finds functions that return a struct in one file and are declared with a plain or no result in another.

The PSP passes a returned struct as an output pointer, so both forms are the same call there. Other machines
differ, and the caller's stack ends up shifted.

    python3 port/tools/check_returns.py
"""
import glob
import re

DECLARATION = re.compile(
    r'^[ \t]*(?:(?:extern\s+"C"|extern)\s+)*((?:const |unsigned |struct )*\w+(?:\s*[*&]+)?)\s*'
    r'\b([A-Z]\w*_\w+|func_\w+)\s*\([^;{}=]*\)\s*(?=;|\{|$)', re.M)
PLAIN = set('void int float char short bool signed unsigned long size_t u8 u16 u32 s8 s16 s32 f32 double FLO_type DecryptOpen '
            'AuthOpen'.split()) | {'unsigned int', 'unsigned char', 'unsigned short', 'long long', 'unsigned long long'}
KEYWORDS = {'return', 'else', 'new', 'delete', 'typedef', 'case'}
# The PSP half of `#ifdef CCC_PORT` does not count.
PSP_ONLY = re.compile(r'#ifndef CCC_PORT\n.*?#endif|(?<=\n)#else\n(?:(?!#if).)*?#endif', re.S)


def main():
    found = {}
    for path in glob.glob('src/**/*.c*', recursive=True) + glob.glob('include/**/*.h', recursive=True):
        text = open(path, encoding='utf-8', errors='replace').read()
        if 'CCC_PORT' in text:
            text = PSP_ONLY.sub('', text)
        for match in DECLARATION.finditer(text):
            result = ' '.join(match[1].split())
            if result not in KEYWORDS:
                found.setdefault(match[2], {}).setdefault(result, set()).add(path)
    count = 0
    for name, results in sorted(found.items()):
        plain = [r for r in results if r in PLAIN or '*' in r or '&' in r]
        if plain and len(plain) < len(results):
            count += 1
            print(name, ', '.join('%s in %s' % (r, min(paths)) for r, paths in sorted(results.items())))
    print('%d functions declared both ways' % count)


if __name__ == '__main__':
    main()
