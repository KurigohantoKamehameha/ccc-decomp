import runpy
B = runpy.run_path('work/b47.py'); CH = B['CH']; X = B['X']; SND = B['SND']; CL = B['CL']
CANDS = {
 'func_08911308': [CH + X + 'int func_089115C0(int);\n' + X + 'void func_0899B8AC(int, int);\n' + X + 'void func_0899B9CC(int, int);\n' + X + v for v in [
   'void func_08911308(int id, int v){ int i = func_089115C0(id); if (i == -1) return; func_0899B8AC((D_08A29A98 + i)->f18, v); func_0899B9CC((D_08A29A98 + i)->f18, v); }',
   'void func_08911308(int id, int v){ unsigned int i = func_089115C0(id); if (i == (unsigned int)-1) return; func_0899B8AC(D_08A29A98[i].f18, v); func_0899B9CC(D_08A29A98[i].f18, v); }',
   'void func_08911308(int id, int v){ int i = func_089115C0(id); int off; if (i == -1) return; off = i * sizeof(Ch); func_0899B8AC(((Ch*)((char*)D_08A29A98 + off))->f18, v); func_0899B9CC(((Ch*)((char*)D_08A29A98 + off))->f18, v); }']],
 'func_0891152C': [CH + X + 'unsigned char D_08A29A9C;\n' + X + 'int sceKernelWaitThreadEnd(int, void*);\n' + X + 'int sceKernelDeleteThread(int);\n' + X + v for v in [
   'int func_0891152C(void){ Ch* t = D_08A29A98; D_08A29A9C = 0; sceKernelWaitThreadEnd(t->f0, 0); sceKernelDeleteThread(D_08A29A98->f0); return 0; }',
   'int func_0891152C(void){ int th; D_08A29A9C = 0; th = D_08A29A98->f0; sceKernelWaitThreadEnd(th, 0); sceKernelDeleteThread(D_08A29A98->f0); return 0; }']],
 'func_08911574': [CH + X + v for v in [
   'void func_08911574(void){ int i; Ch* c = D_08A29A98; for (i = 0; i < 32; i++, c++) { c->f4 = 0; c->b28 = 0; c->f8 = 0; c->fC = 0; c->f10 = 0; c->f14 = 0; c->f18 = 0; c->b30 = 0; c->b31 = 0; c->b32 = 0; } }',
   'void func_08911574(void){ int i; for (i = 0; i < 32; i++) { D_08A29A98[i].f4 = 0; D_08A29A98[i].b28 = 0; D_08A29A98[i].f8 = 0; D_08A29A98[i].fC = 0; D_08A29A98[i].f10 = 0; D_08A29A98[i].f14 = 0; D_08A29A98[i].f18 = 0; D_08A29A98[i].b30 = 0; D_08A29A98[i].b31 = 0; D_08A29A98[i].b32 = 0; } }']],
 'func_089115C0': [CH + X + v for v in [
   'int func_089115C0(int id){ int r = -1; int i; Ch* c = D_08A29A98; for (i = 0; i < 32; i++, c++) { if (c->b28 && c->f14 == id) return i; } return r; }',
   'int func_089115C0(int id){ int i; for (i = 0; i < 32; i++) { if (D_08A29A98[i].b28 && D_08A29A98[i].f14 == id) return i; } return -1; }',
   'int func_089115C0(int id){ int r = -1; int i; Ch* c = D_08A29A98; for (i = 0; i < 32; i++, c++) { if (c->b28 && c->f14 == id) { r = i; break; } } return r; }']],
 'func_089123AC': [SND + X + 'void func_08911190(int, int);\n' + X + v for v in [
   'void func_089123AC(Snd* s, int ch, int v){ int n; float f; if (!ch) return; f = s->b61; n = (int)(v * (f / 10.0f)); if (n < 0) n = 0; else if (n > 0x7F) n = 0x7F; func_08911190(ch, n); }',
   'void func_089123AC(Snd* s, int ch, int v){ int n; if (!ch) return; n = (int)((float)v * ((float)s->b61 / 10.0f)); if (n < 0) n = 0; else if (n > 0x7F) n = 0x7F; func_08911190(ch, n); }']],
 'func_08912B18': ['struct O { char pad[0x468]; int a[1]; };\n' + X + 'int func_08912CCC(O*, int, int);\n' + X + 'void func_08912B70(O*, int, int);\n' + X + v for v in [
   'void func_08912B18(O* o, int i, int x){ int k = i; int y = x; if (func_08912CCC(o, i, x)) func_08912B70(o, o->a[k], y); }',
   'int func_08912B18(O* o, int i, int x){ if (!func_08912CCC(o, i, x)) return 0; func_08912B70(o, o->a[i], x); return 1; }'.replace('return 0; func_08912B70(o, o->a[i], x); return 1;', 'return 0; func_08912B70(o, o->a[i], x); return 0;')]],
}
