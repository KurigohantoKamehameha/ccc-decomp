/* 0x088F2C64 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Camera_SetAt: copies the target Vec4 and marks the view dirty. */
struct Vec4 { float x, y, z; int w; };
struct Camera { unsigned int dirty; int f4, f8; int fC; int f10; float fov; float f18; float f1C; Vec4 eye; Vec4 at; Vec4 up; };
extern "C" void func_088F2C64(Camera* c, const Vec4* v){ c->at = *v; c->dirty |= 2; }
