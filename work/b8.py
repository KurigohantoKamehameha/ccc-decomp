X = 'extern "C" '
CAM = ('struct Vec4 { float x, y, z, w; };\n'
       'struct Camera { unsigned int dirty; int f4, f8; int fC; int f10; float fov; float f18; float f1C; Vec4 eye; Vec4 at; Vec4 up; char pad[0xC0 - 0x50]; float fC0; float fC4; float fC8; };\n')
CANDS = {
 'func_088F29CC': ['struct P { void* v; int key; };\nstruct M { int a; P* items; int count; };\n'+X+'void* func_088F29CC(M* m, int key){ int i; if (m) { for (i = 0; i < m->count; i++) { if (m->items[i].key == key) return m->items[i].v; } } return 0; }',
                   'struct P { void* v; int key; };\nstruct M { int a; P* items; int count; };\n'+X+'void* func_088F29CC(M* m, int key){ int i; P* p; if (!m) return 0; for (i = 0; i < m->count; i++) { p = &m->items[i]; if (p->key == key) return p->v; } return 0; }'],
 'func_088F2AD0': [X+'void func_088E1B34(void*);\n'+X+'void func_088F2AD0(void* p, int flag){ if (p && (flag & 1)) func_088E1B34(p); }'],
 'func_088F2AFC': [CAM+X+'void func_088F2AFC(Camera* c, int v){ c->fC = v; c->dirty |= 1; }'],
 'func_088F2B10': [CAM+X+'void func_088F2B10(Camera* c, int v){ c->f10 = v; c->dirty |= 1; }'],
 'Camera_SetFov': [CAM+X+'void Camera_SetFov(Camera* c, float v){ c->fov = v; c->dirty |= 1; }'],
 'func_088F2B38': [CAM+X+'void func_088F2B38(Camera* c, float v){ c->f18 = v; c->dirty |= 1; }'],
 'func_088F2B4C': [CAM+X+'float func_088F2B4C(Camera* c){ return c->f18; }'],
 'func_088F2B54': [CAM+X+'void func_088F2B54(Camera* c, float v){ c->f1C = v; c->dirty |= 1; }'],
 'func_088F2B68': [CAM+X+'float func_088F2B68(Camera* c){ return c->f1C; }'],
 'func_088F2C24': [CAM+X+'void func_088F2C24(Camera* c, const Vec4* v){ c->eye = *v; c->dirty |= 2; }'],
 'func_088F2C64': [CAM+X+'void func_088F2C64(Camera* c, const Vec4* v){ c->at = *v; c->dirty |= 2; }'],
 'func_088F2CA4': [CAM+X+'void func_088F2CA4(Camera* c, const Vec4* v){ c->up = *v; c->dirty |= 2; }'],
 'func_088F2E00': [CAM+X+'float* func_088F2CE4(Camera*);\n'+X+'void func_089992E8(float, float);\n'+X+'void func_088F2E00(Camera* c){ func_088F2CE4(c); func_089992E8(c->fC0, c->fC8); }'],
 'func_088F35D8': [X+'float* func_088F2CE4(void*);\n'+X+'void func_088E3264(float*);\n'+X+'void func_088F35D8(void* c){ func_088E3264(func_088F2CE4(c)); }'],
 'func_088F35FC': [X+'float* func_088F2B70(void*);\n'+X+'void func_088E3224(float*);\n'+X+'void func_088F35FC(void* c){ func_088E3224(func_088F2B70(c)); }'],
 'func_088F5A1C': [X+'void func_0890C958(void*);\n'+X+'void func_088F5A1C(void* h){ if (h) func_0890C958(h); }'],
}
