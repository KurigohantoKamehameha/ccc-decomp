#!/usr/bin/env python3
"""Write port/tests/struct_layout.cpp: the size of every structure of the game and the places of its members on the PSP.

The names come from the debug information of a host compiler, the numbers from the original compiler. The build then compares
them with its own, so it needs neither. Run it again after a structure in include/game changed.

  python3 port/tools/struct_layout.py i686-linux-gnu-g++
"""
import os
import re
import struct
import subprocess
import sys
import tempfile

from elftools.elf.elffile import ELFFile

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
sys.path.insert(0, os.path.join(ROOT, 'tools'))
import lm
import lmrun

OUT = os.path.join(ROOT, 'port/tests/struct_layout.cpp')
# It has another view of a structure that task.h has as well.
LEFT_OUT = {'task_internal.h'}
PART = 1500


def list_headers():
    names = sorted(os.listdir(os.path.join(ROOT, 'include/game')))
    return ['game/' + n for n in names if n.endswith('.h') and n not in LEFT_OUT]


def read_structures(compiler, headers):
    """Name and members of every structure with a name, in order."""
    with tempfile.TemporaryDirectory() as folder:
        source, compiled = folder + '/all.cpp', folder + '/all.o'
        open(source, 'w').write(''.join('#include "%s"\n' % h for h in headers))
        subprocess.run([compiler, '-m32', '-g', '-gdwarf-4', '-fno-eliminate-unused-debug-types', '-w', '-I' + ROOT + '/include',
                        '-c', source, '-o', compiled], check=True)
        with open(compiled, 'rb') as file:
            return read_debug(ELFFile(file).get_dwarf_info())


def read_debug(debug):
    found = {}
    for unit in debug.iter_CUs():
        for entry in unit.get_top_DIE().iter_children():
            name = entry.attributes.get('DW_AT_name')
            target = entry
            if entry.tag == 'DW_TAG_typedef' and 'DW_AT_type' in entry.attributes:
                target = entry.get_DIE_from_attribute('DW_AT_type')
                if 'DW_AT_name' in target.attributes:
                    continue
            if not name or target.tag not in ('DW_TAG_structure_type', 'DW_TAG_union_type') or 'DW_AT_declaration' in target.attributes:
                continue
            members = [m.attributes['DW_AT_name'].value.decode() for m in target.iter_children()
                       if m.tag == 'DW_TAG_member' and 'DW_AT_name' in m.attributes and 'DW_AT_bit_size' not in m.attributes
                       and 'DW_AT_external' not in m.attributes]
            name = name.value.decode()
            if re.fullmatch(r'\w+', name):
                found[name] = [m for m in members if not m.startswith('_vptr')]
    return sorted(found.items())


def measure(headers, expressions):
    """The values of the expressions with the original compiler."""
    text = lm.expand(''.join('#include "%s"\n' % h for h in headers), set())
    text += '\nextern "C" const unsigned int g_Facts[] = {\n%s\n};\n' % ',\n'.join(expressions)
    compiled, log = lmrun.compile_src(text, '-O2 CPP', 'layout')
    if not compiled:
        sys.exit(log[-2000:])
    symbols, sections, _ = lmrun.read_object(open(compiled, 'rb').read())
    symbol = next(s for s in symbols if s.name == 'g_Facts')
    data = sections[symbol['st_shndx']][2][symbol['st_value']:]
    if not data:
        sys.exit('the original compiler did not work out the values')
    return struct.unpack_from('<%dI' % len(expressions), data)


def main():
    headers = list_headers()
    structures = read_structures(sys.argv[1], headers)
    facts = []
    for name, members in structures:
        facts.append(('SIZE(%s' % name, 'sizeof(%s)' % name))
        facts += [('PLACE(%s, %s' % (name, m), '(unsigned int)&((%s *)0)->%s' % (name, m)) for m in members]
    values = []
    for start in range(0, len(facts), PART):
        values += measure(headers, [f[1] for f in facts[start:start + PART]])
    lines = ['%s, 0x%X);' % (f[0], v) for f, v in zip(facts, values)]
    with open(OUT, 'w') as file:
        file.write('// Written by port/tools/struct_layout.py. The numbers are those of the original compiler for the PSP.\n')
        file.write(''.join('#include "%s"\n' % h for h in headers))
        file.write('\n#include <stddef.h>\n\n')
        file.write('#define SIZE(type, size) static_assert(sizeof(type) == size, "size of " #type)\n')
        file.write('#define PLACE(type, member, place) static_assert(offsetof(type, member) == place, "place of " #type "::" #member)\n\n')
        file.write('\n'.join(lines) + '\n')
    print('%d structures, %d members' % (len(structures), len(facts) - len(structures)))


main()
