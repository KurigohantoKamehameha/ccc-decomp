/* 0x088BAA88 — matches SNC 1.2.7503.0 -O2 -Xc=cp. */
struct T { float a, b, c, d; };
extern "C" void func_088BAA88(struct T *d, const struct T *s){ *d = *s; }
