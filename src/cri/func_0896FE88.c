/* 0x0896FE88 — matches Sony psp-gcc 1.7.1 (GCC 3.3.3) -O2 -G0. */
extern char D_08A21B14[1]; char* func_0898D68C(const char*, const char*); long strtol(const char*, char**, int);
int func_0896FE88(const char* s, int* out){ char* e; char* p; int v; if (out) *out = -1; if (s == 0) return 0; p = func_0898D68C(s, D_08A21B14); if (p == 0) return 0; v = strtol(p + 3, &e, 0); if (v < 0) return 0; if (out) *out = v; return 1; }
