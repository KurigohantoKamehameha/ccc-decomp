/* 0x0890ACB8 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Releases the held animation (+0x1C). */
struct K { float f0; float f4; };
struct C { char pad[0x18]; void* vt; K* f1C; };
extern "C" void func_0890C958(void*);
extern "C" void func_0890ACB8(C* c){ if (c->f1C) { func_0890C958(c->f1C); c->f1C = 0; } }
