import runpy
B = runpy.run_path('work/b35.py'); G = B['G']; X = B['X']
P = G + X + 'void* D_08A29B10;\n' + X + 'int func_08914714(void*);\n' + X + 'void* func_088E11BC(void);\n' + X + 'int func_088E12E4(void*);\n'
CANDS = {'func_0890B6E8': [P + X + v for v in [
  'int func_0890B6E8(void){ if (!func_0890B188()->b29) return D_08A29B10 ? func_08914714(D_08A29B10) : 0; else { void* v = func_088E11BC(); return v ? func_088E12E4(v) : 0; } }',
  'int func_0890B6E8(void){ void* p; if (!func_0890B188()->b29) { p = D_08A29B10; } else { p = func_088E11BC(); if (p) return func_088E12E4(p); return 0; } if (p) return func_08914714(p); return 0; }',
  'static inline int A(void){ void* p = D_08A29B10; if (!p) return 0; return func_08914714(p); }\nstatic inline int Bf(void){ void* p = func_088E11BC(); if (!p) return 0; return func_088E12E4(p); }\n' + X + 'int func_0890B6E8(void){ if (!func_0890B188()->b29) return A(); return Bf(); }',
  'static inline int A(void){ if (D_08A29B10) return func_08914714(D_08A29B10); return 0; }\nstatic inline int Bf(void){ void* p = func_088E11BC(); if (p) return func_088E12E4(p); return 0; }\n' + X + 'int func_0890B6E8(void){ if (func_0890B188()->b29) return Bf(); return A(); }']]}
