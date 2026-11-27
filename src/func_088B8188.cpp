/* 0x088B8188 — matches SNC 1.2.7503.0 -O2 -Xc=cp. */
struct T { int x; void *p; };
struct S { struct T *t; };
extern "C" int func_088E4D08(void *, int);
extern "C" int func_088B8188(struct S *s, int i){ if (i < 0 || s->t == 0) return -1; return func_088E4D08(s->t->p, i); }
