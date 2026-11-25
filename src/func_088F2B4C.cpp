/* 0x088F2B4C — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Camera: near plane getter. */
struct Vec4 { float x, y, z, w; };
struct Camera { unsigned int dirty; int f4, f8; int fC; int f10; float fov; float f18; float f1C; Vec4 eye; Vec4 at; Vec4 up; char pad[0xC0 - 0x50]; float fC0; float fC4; float fC8; };
extern "C" float func_088F2B4C(Camera* c){ return c->f18; }
