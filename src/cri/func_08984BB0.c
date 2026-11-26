/* 0x08984BB0 — matches GCC 3.3.3 PSP build (tools/gcc33) -O2 -G0 -mabi=eabi -mlong32 -mgp32 -mno-abicalls -mips2 -mgas -msplit-addresses -mtune=r4000 -msingle-float. */
int func_08984BB0(int a, int b){ return ((a + 7) / 8 * 8 & ~7) * b + ((b + 7) / 8 * 8 & ~7) + 0x70; }
