/* 0x08973EA0 — matches GCC 3.3.3 PSP build (tools/gcc33) -O2 -G0 -mabi=eabi -mlong32 -mgp32 -mno-abicalls -mips2 -mgas -msplit-addresses -mtune=r4000 -msingle-float -funroll-loops. */
extern int D_08A2B668; extern int* D_08AF0F70; extern int D_08AF0F74;
int* func_08973EA0(int* mem, int n){ int* q; int i; D_08A2B668 = 1; mem = (int*)(((int)mem + 31) & ~31); D_08AF0F70 = mem; D_08AF0F74 = 0; q = mem; for (i = 0; i < n; i++) { q[0] = 0; q[1] = 0; q += 2; } return q; }
