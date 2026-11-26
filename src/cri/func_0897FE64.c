/* 0x0897FE64 — matches Sony psp-gcc 1.7.1 (GCC 3.3.3) -O2 -G0. */
struct S { char p[0x28]; long long f28; char q[0x30]; }; void* func_0898D2BC(void*, int, int); extern long long D_08A2B7F0;
struct S* func_0897FE64(struct S* s){ func_0898D2BC(s, 0, 0x60); s->f28 = D_08A2B7F0; return s; }
