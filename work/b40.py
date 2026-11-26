X = 'extern "C" '
FL = __import__('runpy').run_path('work/b38.py')['FL']
FU = FL.replace('int f44;', 'unsigned int f44;')
CANDS = {'func_0890E0F0': [F + X + 'void func_0890DA58(F*);\n' + X + v for F in (FU, FL) for v in [
   'int func_0890E0F0(F* f){ if (f) { if (f->f44 != 0x32 && f->f44 != 0x33) { if (f->f44 == 0x14) f->f44 = 0x32; else func_0890DA58(f); return 1; } } return 0; }',
   'int func_0890E0F0(F* f){ if (f) { if (0x32 != f->f44 && 0x33 != f->f44) { if (0x14 == f->f44) f->f44 = 0x32; else func_0890DA58(f); return 1; } } return 0; }']]}
