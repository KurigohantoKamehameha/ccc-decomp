/* 0x0890AC1C — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Constructor: base constructor, then clears the held animation. */
struct K { float f0; float f4; };
struct C { char pad[0x18]; void* vt; K* f1C; };
extern "C" void func_0890E63C(C*);
extern "C" C* func_0890AC1C(C* c){ func_0890E63C(c); c->f1C = 0; return c; }
