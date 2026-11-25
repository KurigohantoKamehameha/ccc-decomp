#!/usr/bin/env python3
"""Compact one-line-per-function listing: show.py FUNC..."""
import re, sys
sys.path.insert(0, 'tools')
from target import lines_of
for f in sys.argv[1:]:
    ls = [re.sub(r'\s+', ' ', l.split(' /*')[0]).strip().replace('$', '') for l in lines_of(f)]
    print('==', f, '|', ' | '.join(ls))
