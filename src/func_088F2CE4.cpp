/* 0x088F2CE4 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Camera: view matrix, rebuilt if dirty (flag 2 -> 0x44). */
struct Vec4 { float x, y, z, w; };
struct Camera { unsigned int dirty; int f4, f8; int width; int height; float fov; float znear; float zfar;
  Vec4 eye; Vec4 at; Vec4 up; float roll; int pad[3]; float proj[16]; float view[16]; };
extern "C" void* memcpy(void*, const void*, unsigned int);
extern "C" void func_08999570(float*, float, float, float, float);
extern "C" void func_089994E4(float*, const Vec4*, const Vec4*, const Vec4*);
extern "C" void func_08998CE0(float*, const float*, float);
extern "C" void func_088F2BC0(Camera*);
extern "C" void func_088F2D34(Camera*);
extern "C" float* func_088F2CE4(Camera* c){ if (c->dirty & 2) { func_088F2D34(c); c->dirty = (c->dirty & ~2) | 0x44; } return c->view; }
