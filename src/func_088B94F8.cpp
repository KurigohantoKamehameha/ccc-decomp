/* 0x088B94F8 — matches SNC 1.2.7503.0 -O2 -Xc=cp. */
struct T { char pad[68]; void *vt; };
extern "C" char D_08A2CBD8[1];
extern "C" void func_088E1B34(void *);
extern "C" void func_088B94F8(struct T *t, int f){ if (t) { t->vt = D_08A2CBD8; if (f & 1) func_088E1B34(t); } }
