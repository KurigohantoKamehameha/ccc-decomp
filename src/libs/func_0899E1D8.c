/* 0x0899E1D8 — matches Sony psp-gcc 1.7.1 (GCC 3.3.3) -O2 -G0 -frename-registers. */
typedef struct { char p[0x64]; int f64; } E; extern int D_08A2C494; extern unsigned int D_08AF4EC0; extern E D_08AF4ED4[1];
int func_0899E1D8(unsigned int i, int v){ if (D_08A2C494 == -1) return 0x80450001; if (i >= D_08AF4EC0) return 0x80450011; D_08AF4ED4[i].f64 = v; return 0; }
