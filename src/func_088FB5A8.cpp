/* 0x088FB5A8 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Sets field +0x1A0. */
struct T { char pad[0x1A0]; int f1A0; };
extern "C" void func_088FB5A8(T* t, int v){ t->f1A0 = v; }
