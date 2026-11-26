/* 0x0899C6D0 — matches Sony psp-gcc 1.7.1 (GCC 3.3.3) -O2 -G0 -frename-registers. */
extern void* D_08AF4C9C; extern int D_08AF4CA0[0x80];
int func_0899C6D0(void* p){ unsigned int i; if (p == 0) return -1; D_08AF4C9C = p; for (i = 0; i < 0x80; i++) D_08AF4CA0[i] = 0; return 0; }
