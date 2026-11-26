/* 0x0899C18C — matches Sony psp-gcc 1.7.1 (GCC 3.3.3) -O2 -G0 -frename-registers. */
typedef struct { int v; int a, b, c; } E; typedef struct { char p[0x10]; unsigned int lo, hi; char q[8]; E e[1]; } T; int func_0899C328(int, T**);
int func_0899C18C(int a, unsigned int i, E** out){ T* t; if (func_0899C328(a, &t) < 0) return -1; if (i < t->lo || t->hi < i) return -1; *out = &t->e[i - t->lo]; return (t->e[i - t->lo].v != -1) ? 0 : -1; }
