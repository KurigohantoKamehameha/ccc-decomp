/* 0x0897AE04 — matches GCC 3.3.3 PSP build (tools/gcc33) -O2 -G0 -mabi=eabi -mlong32 -mgp32 -mno-abicalls -mips2 -mgas -msplit-addresses -mtune=r4000 -msingle-float. */
struct T { char p[0xB4]; int fB4; }; void func_0897C2D8(void); void func_08985F94(int); void func_0897AE68(struct T*);
void func_0897AE04(struct T* t){ if (t->fB4 == 1) { do { func_0897C2D8(); func_08985F94(10); } while (t->fB4 == 1); } func_0897AE68(t); }
