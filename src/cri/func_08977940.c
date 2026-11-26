/* 0x08977940 — matches GCC 3.3.3 PSP build (tools/gcc33) -O2 -G0 -mabi=eabi -mlong32 -mgp32 -mno-abicalls -mips2 -mgas -msplit-addresses -mtune=r4000 -msingle-float -funroll-loops. */
void func_08977940(char* buf, int n){ unsigned i; buf[0] = '*'; for (i = 0; i < 9; i++) { buf[9 - i] = '0' + n % 10; n /= 10; } buf[10] = 0; }
