/* 0x0897DEA4 — matches GCC 3.3.3 PSP build (tools/gcc33) -O2 -G0 -mabi=eabi -mlong32 -mgp32 -mno-abicalls -mips2 -mgas -msplit-addresses -mtune=r4000 -msingle-float -funroll-loops. */
struct O { char p[0x44]; int f44; }; extern struct O* D_08AF1510[8]; void func_08977140(int);
void func_0897DEA4(void){ int i; for (i = 0; i < 8; i++) { if (D_08AF1510[i]) func_08977140(D_08AF1510[i]->f44); } }
