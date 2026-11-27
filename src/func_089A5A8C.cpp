/* 0x089A5A8C — matches SNC 1.2.7503.0 -O2 -Xc=cp. */
struct T { void *vt; };
extern "C" char D_08A2D4E0[1];
extern "C" void func_088E1B34(void *);
extern "C" void func_089A5A8C(struct T *t, int f){ if (t) { t->vt = D_08A2D4E0; if (f & 1) func_088E1B34(t); } }
