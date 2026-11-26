/* 0x08977428 — matches Sony psp-gcc 1.7.1 (GCC 3.3.3) -O2 -G0. */
struct S { char p[0x54]; int f54, f58; }; int func_0897A5A4(int);
int func_08977428(struct S* s){ int r = s->f58; if (r) { s->f58 = 0; return r; } return func_0897A5A4(s->f54); }
