/* 0x0897C448 — matches GCC 3.3.3 PSP build (tools/gcc33) -O2 -G0 -mabi=eabi -mlong32 -mgp32 -mno-abicalls -mips2 -mgas -msplit-addresses -mtune=r4000 -msingle-float -fno-cse-follow-jumps. */
extern char D_08A23E34[1]; void func_08984A78(int, const char*, int); int func_0897C704(int);
struct T { char p[0xA8]; int fA8; };
int func_0897C448(struct T* t, int* out){ if (t != 0) { if (out != 0) *out = func_0897C704(t->fA8); return 0; } func_08984A78(0, D_08A23E34, -2); return -2; }
