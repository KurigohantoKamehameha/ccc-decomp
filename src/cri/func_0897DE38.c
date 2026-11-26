/* 0x0897DE38 — matches GCC 3.3.3 PSP build (tools/gcc33) -O2 -G0 -mabi=eabi -mlong32 -mgp32 -mno-abicalls -mips2 -mgas -msplit-addresses -mtune=r4000 -msingle-float. */
extern char D_08A24134[1], D_08A24140[1]; void func_08984A78(int, const char*, int); struct D { char p[0x44]; int f44; }; extern struct D* D_08AF1510[1];
int func_0897DE38(unsigned id){ struct D* d; if (id >= 8) { func_08984A78(0, D_08A24134, -2); return 0; } d = D_08AF1510[id]; if (d == 0) { func_08984A78(0, D_08A24140, -6); return 0; } return d->f44; }
