/* 0x0897BF90 — matches GCC 3.3.3 PSP build (tools/gcc33) -O2 -G0 -mabi=eabi -mlong32 -mgp32 -mno-abicalls -mips2 -mgas -msplit-addresses -mtune=r4000 -msingle-float. */
struct S { char p[0xB4]; int fB4; }; void func_0897BDD8(struct S*);
void func_0897BF90(struct S* s){ for (;;) { if (s->fB4 != 1) break; func_0897BDD8(s); } }
