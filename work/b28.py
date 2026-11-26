import runpy
B = runpy.run_path('work/b27.py'); C = B['CANDS']; O = B['O']; X = B['X']
FL = ['-O1 -Xc=cp', '-O3 -Xc=cp', '-Os -Xc=cp', '-O2 -Xc=cp -Xsched=1', '-O2 -Xc=cp -Xsched=2', '-O2 -Xc=cp -Xreg=1']
CANDS = {f: ['//FLAGS:%s\n' % fl + C[f][0] for fl in FL] for f in ['func_0890776C', 'func_08907780', 'func_089077D8', 'func_08907810', 'func_089078BC']}
CANDS['func_089017EC'] = [O + X + 'int func_088F0FD8(E24*);\n' + X + v for v in [
  'int func_089017EC(O* o, int i){ int j = o->f4->f14[i].f2C; if (j != -1) return func_088F0FD8(&o->f140[j]) + 14 + 2 + 1; return 9; }',
  'int func_089017EC(O* o, int i){ int n = 0; int j = o->f4->f14[i].f2C; if (j != -1) n = func_088F0FD8(&o->f140[j]) + 14; return n + 2 + 1; }'.replace('n = 0', 'n = 6'),
  'int func_089017EC(O* o, int i){ int n = 6; int j = o->f4->f14[i].f2C; if (j != -1) { n = func_088F0FD8(&o->f140[j]) + 14; n += 2; } return n + 1; }']]
CANDS['func_08908D18'] = [X + v for v in [
  'int func_08908D18(int t){ switch (t) { case 0: return 0x10; case 1: return 0x10; case 2: return 0x100; case 3: return 0x100; } return 0; }',
  'int func_08908D18(int t){ switch (t) { case 0: case 1: return 0x10; case 2: case 3: return 0x100; default: return 0; } }',
  'int func_08908D18(int t){ int r = 0; switch (t) { case 0: case 1: r = 0x10; break; case 2: r = 0x100; break; case 3: r = 0x100; break; } return r; }',
  'int func_08908D18(int t){ switch (t) { case 0: case 1: return 0x10; case 2: return 0x100; case 3: return 0x100; default: return 0; } }']]
