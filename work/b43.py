import runpy
X = 'extern "C" '
B42 = runpy.run_path('work/b42.py'); PD = runpy.run_path('work/b41.py')['PD']
H = X + 'int sceCtrlSetSamplingMode(int);\n' + X + 'int sceCtrlSetSamplingCycle(int);\n' + X + 'void func_0890E89C(Pad*);\n' + X + 'void func_0890E8CC(Pad*, unsigned char, unsigned char);\n'
E2 = 'struct E8 { int a; unsigned char b; char p[3]; };\nstruct O { char pad[0x20]; E8 e[2]; };\n'
ANG = X + 'float D_08A29A58;\n'
FA = 'static inline float Abs(float x){ return __builtin_fabsf(x); }\n'
CANDS = {
 'func_0890E80C': [PD + H + X + 'Pad* func_0890E80C(Pad* p){ unsigned char on = 1; sceCtrlSetSamplingMode(1); sceCtrlSetSamplingCycle(0); p->b0 = on; p->f4 = 0; p->f8 = 0; func_0890E89C(p); func_0890E8CC(p, 1, 0); return p; }',
                   PD + H + X + 'Pad* func_0890E80C(Pad* p){ int on = 1; sceCtrlSetSamplingMode(1); sceCtrlSetSamplingCycle(0); p->b0 = on; p->f4 = 0; p->f8 = 0; func_0890E89C(p); func_0890E8CC(p, 1, 0); return p; }'],
 'func_0890EEF0': [X + 'char D_08B64380[];\n' + X + 'char D_08A29A38[];\n' + X + 'void* func_0890E80C(void*);\n' + X + 'void func_08987F38(void*);\n' + X + 'void func_0890EEF0(void){ func_0890E80C(D_08B64380); func_08987F38(D_08A29A38); }'],
 'func_0890F158': [X + 'void func_0890F158(void){ for (;;) { } }', X + 'void func_0890F158(void){ while (1); }'],
 'func_0890F1EC': [E2 + X + 'void func_0890F1EC(O* o, unsigned char v){ int i; for (i = 0; i < 2; i++) o->e[i].b = v; }'],
 'func_0890F210': [E2 + X + v for v in ['unsigned char func_0890F210(O* o){ unsigned char r = 0; int i; for (i = 0; i < 2; i++) r = r || o->e[i].b; return r; }',
                                        'bool func_0890F210(O* o){ bool r = false; int i; for (i = 0; i < 2; i++) r = r || o->e[i].b; return r; }',
                                        'bool func_0890F210(O* o){ bool r = false; int i; for (i = 0; i < 2; i++) r = r || o->e[i].b != 0; return r; }']],
 'func_0890F454': ['struct N { N* next; int a; int f8; };\nstruct L { N* first; };\nstruct O { int a; L* f4; };\nstruct It { N* p; void Next(){ p = p->next; } };\n' + X + 'int func_0890F454(O* o, int n){ It it; int i; it.p = o->f4->first; for (i = 0; i < n; i++) it.Next(); return it.p->f8; }',
                   'struct N { N* next; int a; int f8; };\nstruct L { N* first; };\nstruct O { int a; L* f4; };\n' + X + 'int func_0890F454(O* o, int n){ volatile N* p = o->f4->first; int i; for (i = 0; i < n; i++) p = p->next; return p->f8; }'],
 'func_0890F490': [X + 'void func_0890F790(void*, void*, int);\n' + X + 'void func_0890F490(void* a, void* b){ int i; for (i = 0; i < 8; i++) func_0890F790(a, b, i); }'],
 'func_0890FAAC': [X + 'float func_0890FAAC(float x){ return x * 0.017453292f; }'],
 'func_0890FAC0': [X + 'float func_0890FAC0(float x){ return x * 57.29578f; }'],
 'func_0890FAD4': [ANG + FA + X + 'float func_0890FAD4(float a, float b){ float d = (D_08A29A58 + a) - (D_08A29A58 + b); float p = d + 360.0f; float m = d - 360.0f; if (Abs(d) < Abs(p) && Abs(d) < Abs(m)) return d; if (Abs(p) < Abs(m)) return p; return m; }',
                   ANG + X + 'float fabsf(float);\n' + X + 'float func_0890FAD4(float a, float b){ float d = (D_08A29A58 + a) - (D_08A29A58 + b); float p = d + 360.0f; float m = d - 360.0f; if (fabsf(d) < fabsf(p) && fabsf(d) < fabsf(m)) return d; if (fabsf(p) < fabsf(m)) return p; return m; }'],
 'func_0890FB48': [FA + X + 'float func_0890FAD4(float, float);\n' + X + 'float func_0890FB48(float a, float b){ return Abs(func_0890FAD4(a, b)); }'],
 'func_0890FB68': [X + 'float func_0890FB48(float, float);\n' + X + 'unsigned char func_0890FB68(float a, float b, float tol){ unsigned char r = 0; if (func_0890FB48(a, b) <= tol) r = 1; return r; }',
                   X + 'float func_0890FB48(float, float);\n' + X + 'bool func_0890FB68(float a, float b, float tol){ return func_0890FB48(a, b) <= tol; }'],
 'func_0890FBA4': [X + 'bool func_0890FB68(float, float, float);\n' + X + 'bool func_0890FBA4(float a, float b, float tol){ return !func_0890FB68(a, b, tol); }'],
 'func_0890FC7C': [X + 'float func_089896DC(float, float);\n' + X + 'float func_0890FAC0(float);\n' + X + 'float func_0890FC7C(float a, float b, float c){ return func_0890FAC0(func_089896DC(a, c)); }'],
 'func_0890FD38': [ANG + X + 'void func_0890FD38(void){ D_08A29A58 = 180.0f; }'],
 'func_0890FD4C': [X + 'float func_0890FD4C(float x, float y, float z){ return __builtin_sqrtf(x * x + y * y + z * z); }'],
 'func_0890FE24': ['struct V3 { float x, y, z; };\n' + X + 'V3 D_08B6C478;\n' + X + 'char D_08A29A60[];\n' + X + 'void func_08987F38(void*);\n' + X + 'void func_0890FE24(void){ D_08B6C478.x = 0.0f; D_08B6C478.y = 0.0f; D_08B6C478.z = -1.0f; func_08987F38(D_08A29A60); }'],
 'func_0890FF8C': [X + 'int sceUtilityLoadModule(int);\n' + X + 'int func_0890FF8C(void){ int r = sceUtilityLoadModule(0x300); if (r < 0) return r; r = sceUtilityLoadModule(0x301); if (r < 0) return r; return sceUtilityLoadModule(0x302); }'],
 'func_0890FFD4': [X + 'int sceUtilityUnloadModule(int);\n' + X + 'int func_0890FFD4(void){ int r = sceUtilityUnloadModule(0x302); if (r < 0) return r; r = sceUtilityUnloadModule(0x300); if (r < 0) return r; return sceUtilityUnloadModule(0x301); }'],
 'func_0891022C': [X + 'int func_0891022C(int i){ if (i >= 0 && i < 2) return 1; return 0; }'],
 'func_08910440': [X + 'unsigned char D_08ADFB70[];\n' + X + 'int func_0891022C(int);\n' + X + 'int func_08910440(int i){ if (!func_0891022C(i)) return 0; return D_08ADFB70[i] != 0; }'],
 'func_08910490': [X + 'int D_08ADFB7C[];\n' + X + 'int func_0891022C(int);\n' + X + 'int func_08910490(int i){ int r = 0; if (func_0891022C(i)) r = D_08ADFB7C[i]; return r; }'],
 'func_089104DC': [X + 'unsigned char D_08ADFB72[];\n' + X + 'int D_08ADFB88[];\n' + X + 'int func_08910440(int);\n' + X + 'void func_089104DC(int i){ if (func_08910440(i)) { D_08ADFB72[i] = 1; D_08ADFB88[i] = 0; } }'],
}
