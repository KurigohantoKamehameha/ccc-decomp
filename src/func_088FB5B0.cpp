/* 0x088FB5B0 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Sets field +0x1B0. */
struct T { char pad[0x1B0]; int f1B0; };
extern "C" void func_088FB5B0(T* t, int v){ t->f1B0 = v; }
