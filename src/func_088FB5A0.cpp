/* 0x088FB5A0 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Sets field +0x148. */
struct T { char pad[0x148]; void* f148; };
extern "C" void func_088FB5A0(T* t, void* v){ t->f148 = v; }
