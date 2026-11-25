/* 0x088E5DB4 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Sets a timer field (<<8 fixed point), clamped to the end of the current clip; -1 means jump to the end. */
struct B { int a, b, f8; };
struct A { int a; B* f4; };
struct O { char pad[0xC]; A* fC; char p2[0x10]; int f20; char p3[0xC]; int f30; };
static inline int Min(int a, int b){ if (a < b) return a; return b; }
extern "C" void func_088E5DB4(O* o, int v){ if (v == -1) { if (o->fC) o->f20 = (o->fC->f4->f8 + o->f30) << 8; } else { o->f20 = v << 8; o->f20 = Min((o->fC->f4->f8 + o->f30) << 8, o->f20); } }
