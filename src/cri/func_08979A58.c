/* 0x08979A58 — matches GCC 3.3.3 PSP build (tools/gcc33) -O2 -G0 -mabi=eabi -mlong32 -mgp32 -mno-abicalls -mips2 -mgas -msplit-addresses -mtune=r4000 -msingle-float. */
int func_08979FD4(void); void func_0897A314(int);
int func_08979A58(void){ int r; r = -1; if (func_08979FD4() != 1) { r = -2; func_0897A314(1); } return r; }
