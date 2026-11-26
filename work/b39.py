X = 'extern "C" '
FL = __import__('runpy').run_path('work/b38.py')['FL']
CANDS = {
 'func_0890C2E0': [X + v for v in [
   'int func_0890C2E0(int a, int al){ int t = a + al + 0x58; t = t + al - 1; return t & -al; }',
   'int func_0890C2E0(int a, int al){ int t = a + al; t += 0x58; t += al; t -= 1; return t & -al; }',
   'char* func_0890C2E0(char* a, int al){ return (char*)((int)(a + al + 0x58 + al - 1) & -al); }',
   'int func_0890C2E0(int a, int al){ int b = a + al + 0x58; return (b + al - 1) & -al; }',
   'static inline int Align(int x, int al){ return (x + al - 1) & -al; }\n' + X + 'int func_0890C2E0(int a, int al){ return Align(a + al + 0x58, al); }']],
 'func_0890D84C': [X + 'void func_0897C300(int, int*);\n' + X + 'void func_0897C370(int, long long*);\n' + X + v for v in [
   'int func_0890D84C(int x){ long long v; int st; func_0897C300(x, &st); if (st == 2) { func_0897C370(x, &v); return (int)v; } return -1; }',
   'int func_0890D84C(int x){ int st; func_0897C300(x, &st); if (st == 2) { long long v; func_0897C370(x, &v); return v; } return -1; }']],
 'func_0890D900': ['typedef int (*Fn)(int);\n' + X + 'Fn D_08A29A08;\n' + X + v for v in [
   'int func_0890D900(int a, int b){ if (a == -1) { a = 3; if (D_08A29A08) a = D_08A29A08(b); } return a; }',
   'int func_0890D900(int a, int b){ int r = a; if (r == -1) { Fn f = D_08A29A08; r = 3; if (f) r = f(b); } return r; }',
   'int func_0890D900(int a, int b){ if (a == -1) { if (D_08A29A08) return D_08A29A08(b); return 3; } return a; }']],
 'func_0890E0F0': [FL + X + 'void func_0890DA58(F*);\n' + X + v for v in [
   'int func_0890E0F0(F* f){ if (!f) return 0; switch (f->f44) { case 0x32: case 0x33: return 0; case 0x14: f->f44 = 0x32; return 1; default: func_0890DA58(f); return 1; } }',
   'int func_0890E0F0(F* f){ if (!f) return 0; if (f->f44 == 0x32 || f->f44 == 0x33) return 0; if (f->f44 == 0x14) { f->f44 = 0x32; return 1; } func_0890DA58(f); return 1; }',
   'int func_0890E0F0(F* f){ if (f) { if (f->f44 != 0x32 && f->f44 != 0x33) { if (f->f44 == 0x14) f->f44 = 0x32; else func_0890DA58(f); return 1; } } return 0; }']],
 'func_0890E530': [X + 'char D_089BE758[];\n' + X + 'int func_0890E4F0(int, int, void*);\n' + X + 'int sceKernelCreateCallback(const char*, int (*)(int, int, void*), void*);\n' + X + 'int scePowerRegisterCallback(int, int);\n' + X + 'int D_08A29A18;\n' + X + 'int D_08A29A1C;\n' + X + 'void* D_08A29A24;\n' + X + v for v in [
   'int func_0890E530(void){ D_08A29A18 = sceKernelCreateCallback(D_089BE758, func_0890E4F0, 0); if (D_08A29A18 <= 0) return 0; D_08A29A1C = scePowerRegisterCallback(-1, D_08A29A18); if (D_08A29A1C < 0) return 0; D_08A29A24 = 0; return 1; }',
   'int func_0890E530(void){ int cb; int r; cb = D_08A29A18 = sceKernelCreateCallback(D_089BE758, func_0890E4F0, 0); if (cb <= 0) return 0; r = D_08A29A1C = scePowerRegisterCallback(-1, cb); if (r < 0) return 0; D_08A29A24 = 0; return 1; }']],
 'func_0890D670': [X + 'void* memcpy(void*, const void*, unsigned int);\n' + X + v for v in [
   'int func_0890D670(char* base, unsigned int size, void* dst, unsigned int off, int len){ if (!base) return 0; if (size < off + len) len -= off + len - size; memcpy(dst, base + off, len); return len; }',
   'int func_0890D670(char* base, unsigned int size, void* dst, unsigned int off, int len){ unsigned int end; if (!base) return 0; end = off + len; if (end > size) len -= end - size; memcpy(dst, base + off, len); return len; }',
   'int func_0890D670(char* base, unsigned int size, void* dst, int off, int len){ char* src; unsigned int end; if (base == 0) return 0; end = off + len; src = base + off; if (end > size) len = len - (end - size); memcpy(dst, src, len); return len; }']],
}
