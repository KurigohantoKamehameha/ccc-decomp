/* 0x0897FE1C — matches GCC 3.3.3 PSP build (tools/gcc33) -O2 -G0 -mabi=eabi -mlong32 -mgp32 -mno-abicalls -mips2 -mgas -msplit-addresses -mtune=r4000 -msingle-float. */
extern char D_08A24758[1]; void func_08984A78(int, const char*, int); struct S { char p[0xAB]; char fAB; };
int func_0897FE1C(struct S* s, int v){ int bad = s == 0; if (bad) { func_08984A78(0, D_08A24758, -2); return -2; } s->fAB = v; return 0; }
