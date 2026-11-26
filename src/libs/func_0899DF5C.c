/* 0x0899DF5C — matches Sony psp-gcc 1.7.1 (GCC 3.3.3) -O2 -G0 -frename-registers. */
typedef struct { char p[0x60]; unsigned char f60; char q[7]; } E; extern int D_08A2C494; extern unsigned int D_08AF4EC0; extern E D_08AF4ED4[1];
int func_0899DF5C(unsigned int i, unsigned int v){ if (D_08A2C494 == -1) return 0x80450001; if (i >= D_08AF4EC0) return 0x80450011; if (v >= 0x80) return 0x8045000A; D_08AF4ED4[i].f60 = v; return 0; }
