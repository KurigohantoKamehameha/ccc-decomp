X = 'extern "C" '
D = X + 'void* func_088E1918(int);\n' + X + 'void func_0890E7CC(void*, void*);\n'
body = 'void func_088FB4B8(void* x, void* p){ if (p) func_0890E7CC(func_088E1918(3), p); }'
Q = 'struct V3 { float x, y, z; };\nstruct Q { char pad[0x38]; V3 p; float w; };\nstruct T { int a; Q* f4; };\n'
CANDS = {
 'func_088FB4B8': ['//FLAGS:%s\n' % f + D + X + body for f in ['-O1 -Xc=cp', '-O3 -Xc=cp', '-Os -Xc=cp', '-O2', '-O2 -Xc=cp -Xsched=0', '-O0 -Xc=cp']]
                  + [D + 'struct Cls { static void operator delete(void* p){ if (p) func_0890E7CC(func_088E1918(3), p); } };\n' + X + 'void func_088FB4B8(void* x, void* p){ Cls::operator delete(p); }'],
 'func_088FBE10': ['struct T { unsigned int f0; };\n' + X + 'void func_08904584(T*);\n' + X + 'void func_08905040(T*);\n' + X + 'void func_088FBE10(T* t){ if (t->f0 & 0x20) { func_08904584(t); func_08905040(t); } }'],
 'func_088FC820': [Q + X + v for v in [
   'void func_088FC820(T* t, V3* pos, float* w){ Q* q = t->f4; V3 p; float ww; p.x = q->p.x; p.y = q->p.y; p.z = q->p.z; ww = q->w; if (pos) *pos = p; if (w) *w = ww; }',
   'void func_088FC820(T* t, V3* pos, float* w){ Q* q = t->f4; float v[4]; v[0] = q->p.x; v[1] = q->p.y; v[2] = q->p.z; v[3] = q->w; if (pos) { pos->x = v[0]; pos->y = v[1]; pos->z = v[2]; } if (w) *w = v[3]; }',
   'void func_088FC820(T* t, V3* pos, float* w){ Q* q = t->f4; V3 p; float ww; p.x = q->p.x; p.y = q->p.y; p.z = q->p.z; ww = q->w; if (pos) { pos->x = p.x; pos->y = p.y; pos->z = p.z; } if (w) *w = ww; }',
   'void func_088FC820(T* t, V3* pos, float* w){ float v[3]; float ww; Q* q = t->f4; v[0] = q->p.x; v[1] = q->p.y; v[2] = q->p.z; ww = q->w; if (pos) { pos->x = v[0]; pos->y = v[1]; pos->z = v[2]; } if (w) *w = ww; }']],
}
