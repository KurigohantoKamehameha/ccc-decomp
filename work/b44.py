X = 'extern "C" '
ANG = X + 'float D_08A29A58;\n'
ABS = ['static inline float Abs(float x){ return x < 0.0f ? -x : x; }\n', 'static inline float Abs(float x){ if (x < 0.0f) return -x; return x; }\n', X + 'float fabsf(float);\nstatic inline float Abs(float x){ return fabsf(x); }\n']
CANDS = {
 'func_0890F158': [X + 'void func_0890F158(void){ L: goto L; }', 'static void spin(void){ for (;;); }\n' + X + 'void func_0890F158(void){ spin(); }'],
 'func_0890F454': ['struct N { N* next; int a; int f8; };\nstruct L { N* first; };\nstruct O { int a; L* f4; };\n' + X + 'int func_0890F454(O* o, int n){ N* volatile p = o->f4->first; int i; for (i = 0; i < n; i++) p = p->next; return p->f8; }'],
 'func_0890FAD4': [ANG + A + X + 'float func_0890FAD4(float a, float b){ float d = (D_08A29A58 + a) - (D_08A29A58 + b); float p = d + 360.0f; float m = d - 360.0f; if (Abs(d) < Abs(p) && Abs(d) < Abs(m)) return d; if (Abs(p) < Abs(m)) return p; return m; }' for A in ABS],
 'func_0890FB48': [A + X + 'float func_0890FAD4(float, float);\n' + X + 'float func_0890FB48(float a, float b){ return Abs(func_0890FAD4(a, b)); }' for A in ABS],
 'func_0890FB68': [X + 'float func_0890FB48(float, float);\n' + X + v for v in [
   'unsigned char func_0890FB68(float a, float b, float tol){ unsigned char r = 0; if (func_0890FB48(a, b) <= tol) r = 1; return r; }',
   'unsigned char func_0890FB68(float a, float b, float tol){ int r = 0; if (func_0890FB48(a, b) <= tol) r = 1; return r; }',
   'unsigned char func_0890FB68(float a, float b, float tol){ return func_0890FB48(a, b) <= tol; }']],
 'func_0890FBA4': [X + 'unsigned char func_0890FB68(float, float, float);\n' + X + 'unsigned char func_0890FBA4(float a, float b, float tol){ return !func_0890FB68(a, b, tol); }',
                   X + 'unsigned char func_0890FB68(float, float, float);\n' + X + 'int func_0890FBA4(float a, float b, float tol){ return func_0890FB68(a, b, tol) == 0; }'],
 'func_0890FD4C': [X + 'float sqrtf(float);\n' + X + 'float func_0890FD4C(float x, float y, float z){ return sqrtf(x * x + y * y + z * z); }'],
 'func_0890FE24': ['struct V3 { float x, y, z; };\n' + X + 'V3 D_08B6C478;\n' + X + 'char D_08A29A60[];\n' + X + 'void func_08987F38(void*);\n' + X + v for v in [
   'void func_0890FE24(void){ V3* v = &D_08B6C478; v->x = 0.0f; v->y = 0.0f; v->z = -1.0f; func_08987F38(D_08A29A60); }',
   'void func_0890FE24(void){ D_08B6C478.x = 0.0f; D_08B6C478.y = 0.0f; D_08B6C478.z = -1.0f; func_08987F38(D_08A29A60); }']],
}
