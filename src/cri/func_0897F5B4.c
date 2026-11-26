/* 0x0897F5B4 — matches GCC 3.3.3 PSP build (tools/gcc33) -O2 -G0 -mabi=eabi -mlong32 -mgp32 -mno-abicalls -mips2 -mgas -msplit-addresses -mtune=r4000 -msingle-float -fno-cse-follow-jumps. */
extern char D_08A24528[1]; void func_08984A78(int, const char*, int); int func_0897F768(void*, int);
int func_0897F5B4(void* p, int a, int b){ if (p != 0) return func_0897F768(p, b); func_08984A78(0, D_08A24528, -2); return -2; }
