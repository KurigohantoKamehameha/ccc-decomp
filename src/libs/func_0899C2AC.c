/* 0x0899C2AC — matches Sony psp-gcc 1.7.1 (GCC 3.3.3) -O2 -G0 -frename-registers. */
typedef struct { char p[0x20]; int tab[0x80]; } T; int func_0899C4D8(int, int); int func_0899C448(int, T**);
int func_0899C2AC(int a, int i, int* out){ T* t; if (func_0899C4D8(a, i) < 0) return -1; if (func_0899C448(a, &t) < 0) return -1; *out = a + t->tab[i]; return 0; }
