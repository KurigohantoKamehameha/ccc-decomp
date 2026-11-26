/* 0x0897EA68 — matches GCC 3.3.3 PSP build (tools/gcc33) -O2 -G0 -mabi=eabi -mlong32 -mgp32 -mno-abicalls -mips2 -mgas -msplit-addresses -mtune=r4000 -msingle-float. */
extern char D_08A2433C[1]; void func_08984A78(int, const char*, int); struct S { char p[0x1C]; unsigned f1C; long long f20; };
long long func_0897EA68(struct S* s){ int bad = s == 0; if (bad) { func_08984A78(0, D_08A2433C, -2); return -1; } return s->f20 + s->f1C; }
