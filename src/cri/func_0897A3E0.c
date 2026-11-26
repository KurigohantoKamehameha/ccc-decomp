/* 0x0897A3E0 — matches GCC 3.3.3 PSP build (tools/gcc33) -O2 -G0 -mabi=eabi -mlong32 -mgp32 -mno-abicalls -mips2 -mgas -msplit-addresses -mtune=r4000 -msingle-float -funroll-loops. */
extern int D_08AF14AC[10];
void func_0897A3E0(int v){ int i; for (i = 0; i < 10; i++) { if (D_08AF14AC[i] == v) { D_08AF14AC[i] = 0; return; } } }
