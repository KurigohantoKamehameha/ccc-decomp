/* 0x08878E44 — matches SNC 1.2.7503.0 -O2 -Xc=cp. */
struct T { float x, y; int a, b; };
extern "C" void func_08878E44(struct T *d, const struct T *s){ *d = *s; }
