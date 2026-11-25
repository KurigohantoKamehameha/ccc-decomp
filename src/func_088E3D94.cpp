/* 0x088E3D94 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Sets an RGBA colour (+0x410) and a float (+0x418). */
struct Y { int a, b, c; Y* link; };
struct O { char pad[0x404]; Y* f404; Y* f408; Y* cur; unsigned char col[4]; float t; float x; };
extern "C" void func_088E3D94(O* o, unsigned char r, unsigned char g, unsigned char b, unsigned char a, float x){ o->col[0] = r; o->col[1] = g; o->col[2] = b; o->col[3] = a; o->x = x; }
