import runpy
B = runpy.run_path('work/b31.py'); H = B['H']; X = B['X']
CANDS = {'func_08908DC8': [H + X + v for v in [
  'bool func_08908DC8(H* h, void* dst){ if (!dst) return false; if (func_08908C34(h) != 1) return false; memcpy(dst, h->fC, 0x40); return true; }',
  'enum { T0, T1, T2, T3 };\n' + X + 'int func_08908DC8(H* h, void* dst){ if (!dst) return 0; if (func_08908C34(h) != T1) return 0; memcpy(dst, h->fC, 0x40); return 1; }',
  'int func_08908DC8(H* h, void* dst){ int ok = 0; if (dst && func_08908C34(h) == 1) { memcpy(dst, h->fC, 0x40); ok = 1; } return ok; }',
  'int func_08908DC8(H* h, void* dst){ if (!dst) return 0; switch (func_08908C34(h)) { case 1: memcpy(dst, h->fC, 0x40); return 1; } return 0; }',
  'int func_08908DC8(H* h, void* dst){ if (!dst) return 0; if (func_08908C34(h) == 1) { memcpy(dst, h->fC, 0x40); return 1; } return 0; }']]}
