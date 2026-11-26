/* 0x0899B524 — matches GCC 3.3.3 PSP build (tools/gcc33) -O2 -G0 -mabi=eabi -mlong32 -mgp32 -mno-abicalls -mips2 -mgas -msplit-addresses -mtune=r4000 -msingle-float -frename-registers. */
typedef struct { int a, b, c, d; } E; extern E D_08AF4A9C[1];
void func_0899B524(int i, int a, int b, int c, int d){ D_08AF4A9C[i].a = a; D_08AF4A9C[i].b = b; D_08AF4A9C[i].c = c; D_08AF4A9C[i].d = d; }
