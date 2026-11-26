X = 'extern "C" '
CAM = ('struct Vec4 { float x, y, z, w; };\n'
       'struct Camera { unsigned int dirty; int f4, f8; int width; int height; float fov; float znear; float zfar;\n'
       '  Vec4 eye; Vec4 at; Vec4 up; float roll; int pad[3]; float proj[16]; float view[16]; };\n'
       + X + 'void* memcpy(void*, const void*, unsigned int);\n'
       + X + 'void func_08999570(float*, float, float, float, float);\n'
       + X + 'void func_089994E4(float*, const Vec4*, const Vec4*, const Vec4*);\n'
       + X + 'void func_08998CE0(float*, const float*, float);\n'
       + X + 'void func_088F2BC0(Camera*);\n' + X + 'void func_088F2D34(Camera*);\n')
CANDS = {
 'func_088F2B70': [CAM+X+'float* func_088F2B70(Camera* c){ if (c->dirty & 1) { func_088F2BC0(c); c->dirty = (c->dirty & ~1) | 0x40; } return c->proj; }'],
 'func_088F2CE4': [CAM+X+'float* func_088F2CE4(Camera* c){ if (c->dirty & 2) { func_088F2D34(c); c->dirty = (c->dirty & ~2) | 0x44; } return c->view; }'],
 'func_088F2BC0': [CAM+X+'void func_088F2BC0(Camera* c){ float m[16]; func_08999570(m, c->fov, (float)c->width / (float)c->height, c->znear, c->zfar); memcpy(c->proj, m, 0x40); }'],
 'func_088F2D34': [CAM+X+'void func_088F2D34(Camera* c){ Vec4 eye, at, up; float m[16];\n'
                   ' eye.x = c->eye.x; eye.y = c->eye.y; eye.z = c->eye.z; eye.w = 1.0f;\n'
                   ' at.x = c->at.x; at.y = c->at.y; at.z = c->at.z; at.w = 1.0f;\n'
                   ' up.x = c->up.x; up.y = c->up.y; up.z = c->up.z; up.w = 1.0f;\n'
                   ' func_089994E4(m, &eye, &at, &up); func_08998CE0(m, m, c->roll * 0.017453292f); memcpy(c->view, m, 0x40); }'],
}
