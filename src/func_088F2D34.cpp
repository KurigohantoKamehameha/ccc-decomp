/* 0x088F2D34 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Camera: build the view matrix (look-at from eye/at/up, then roll in degrees). */
struct Vec4 { float x, y, z, w; };
struct Camera { unsigned int dirty; int f4, f8; int width; int height; float fov; float znear; float zfar;
  Vec4 eye; Vec4 at; Vec4 up; float roll; int pad[3]; float proj[16]; float view[16]; };
extern "C" void* memcpy(void*, const void*, unsigned int);
extern "C" void func_08999570(float*, float, float, float, float);
extern "C" void func_089994E4(float*, const Vec4*, const Vec4*, const Vec4*);
extern "C" void func_08998CE0(float*, const float*, float);
extern "C" void func_088F2BC0(Camera*);
extern "C" void func_088F2D34(Camera*);
extern "C" void func_088F2D34(Camera* c){ Vec4 eye, at, up; float m[16];
 eye.x = c->eye.x; eye.y = c->eye.y; eye.z = c->eye.z; eye.w = 1.0f;
 at.x = c->at.x; at.y = c->at.y; at.z = c->at.z; at.w = 1.0f;
 up.x = c->up.x; up.y = c->up.y; up.z = c->up.z; up.w = 1.0f;
 func_089994E4(m, &eye, &at, &up); func_08998CE0(m, m, c->roll * 0.017453292f); memcpy(c->view, m, 0x40); }
