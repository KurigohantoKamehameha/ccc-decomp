/* 0x088F2C24 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Camera_SetEye: copies the eye Vec4 (float x, y, z + int w) and marks the view dirty. */
struct Vec4 { float x, y, z; int w; };
struct Camera { unsigned int dirty; int f4, f8; int fC; int f10; float fov; float f18; float f1C; Vec4 eye; Vec4 at; Vec4 up; };
extern "C" void func_088F2C24(Camera* c, const Vec4* v){ c->eye = *v; c->dirty |= 2; }
