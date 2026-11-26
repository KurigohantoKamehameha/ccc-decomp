/* 0x08977070 — matches Sony psp-gcc 1.7.1 (GCC 3.3.3) -O2 -G0. */
struct S { char p[0x5C]; int f5C; char q[0x2C]; int f8C; char r[0x48]; int fD8; char t[0x20]; }; void func_089854E4(int); void func_08984448(int*); void func_08977314(int); void func_0898D2BC(void*, int, int);
void func_08977070(struct S* s){ if (s->fD8) { func_089854E4(s->fD8); s->fD8 = 0; } if (s->f8C) { func_08984448((int*)s->f8C); s->f8C = 0; } if (s->f5C) { func_08977314(s->f5C); s->f5C = 0; } func_0898D2BC(s, 0, 0xFC); }
