/* 0x088E3BD8 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Deleting destructor (clears the current link first). */
struct Y { int a, b, c; Y* link; };
struct O { char pad[0x404]; Y* f404; Y* f408; Y* cur; unsigned char col[4]; float t; float x; };
extern "C" void func_088E1B34(void*);
extern "C" void func_088E3BD8(O* o, int flag){ if (o) { o->cur = 0; if (flag & 1) func_088E1B34(o); } }
