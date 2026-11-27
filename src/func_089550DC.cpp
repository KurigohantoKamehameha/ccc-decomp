/* 0x089550DC — matches SNC 1.2.7503.0 -O2 -Xc=cp. */
struct W { int off; unsigned short f0 : 1; unsigned short f1 : 1; unsigned short rest : 14; unsigned short h; };
extern "C" void func_089550DC(struct W *s, int base, unsigned short *p){ s->h = p[0]; int o = 0; if (p[1]) o = base + p[1]; s->off = o; s->f1 = p[2] & 1; }
