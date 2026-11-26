import runpy
B = runpy.run_path('work/b41.py'); PD = B['PD']; X = B['X']
H = X + 'int sceCtrlSetSamplingMode(int);\n' + X + 'int sceCtrlSetSamplingCycle(int);\n' + X + 'void func_0890E89C(Pad*);\n' + X + 'void func_0890E8CC(Pad*, unsigned char, unsigned char);\n'
CANDS = {
 'func_0890E80C': [PD + H + X + v for v in [
   'Pad* func_0890E80C(Pad* p){ unsigned char on = 1; sceCtrlSetSamplingMode(1); sceCtrlSetSamplingCycle(0); p->b0 = on; p->f4 = 0; p->f8 = 0; func_0890E89C(p); func_0890E8CC(p, on, 0); return p; }',
   'Pad* func_0890E80C(Pad* p){ int on = 1; sceCtrlSetSamplingMode(on); sceCtrlSetSamplingCycle(0); p->b0 = on; p->f4 = 0; p->f8 = 0; func_0890E89C(p); func_0890E8CC(p, 1, 0); return p; }',
   'Pad* func_0890E80C(Pad* p){ sceCtrlSetSamplingMode(1); sceCtrlSetSamplingCycle(0); p->b0 = true; p->f4 = 0; p->f8 = 0; func_0890E89C(p); func_0890E8CC(p, true, false); return p; }']]
   + [PD.replace('unsigned char b0;', 'bool b0;') + H + X + 'Pad* func_0890E80C(Pad* p){ sceCtrlSetSamplingMode(1); sceCtrlSetSamplingCycle(0); p->b0 = true; p->f4 = 0; p->f8 = 0; func_0890E89C(p); func_0890E8CC(p, 1, 0); return p; }'],
 'func_0890E8CC': [PD + X + 'void func_0890E89C(Pad*);\n' + X + v for v in [
   'void func_0890E8CC(Pad* p, unsigned char a, unsigned char b){ if (p->b0 != a) { p->b0 = a; if (!b) { if (!a) func_0890E89C(p); else p->f8 = 0xFFFF; } } }',
   'void func_0890E8CC(Pad* p, unsigned char a, unsigned char b){ if (p->b0 == a) return; p->b0 = a; if (b) return; if (a == 0) { func_0890E89C(p); return; } p->f8 = 0xFFFF; }']],
 'func_0890E91C': [PD + X + v for v in [
   'unsigned char func_0890E91C(Pad* p, int i, int mod, unsigned int th){ unsigned int v = p->e[i].f10; int r; if (v == 1) return 1; if (v < th) return 0; r = 0; if (v - th == 0 || (v - th) % mod == 0) r = 1; return r; }',
   'unsigned char func_0890E91C(Pad* p, int i, int mod, unsigned int th){ unsigned int v = p->e[i].f10; int r = 0; int d; if (v == 1) return 1; if (v < th) return 0; d = v - th; if (d == 0 || d % mod == 0) r = 1; return r; }',
   'bool func_0890E91C(Pad* p, int i, int mod, unsigned int th){ unsigned int v = p->e[i].f10; bool r; int d; if (v == 1) return true; if (v < th) return false; d = v - th; r = false; if (d == 0 || d % mod == 0) r = true; return r; }',
   'unsigned char func_0890E91C(Pad* p, int i, int mod, unsigned int th){ int r; int d; if (p->e[i].f10 == 1) return 1; if (p->e[i].f10 < th) return 0; d = p->e[i].f10 - th; r = 0; if (d == 0 || d % mod == 0) r = 1; return r; }']],
}
