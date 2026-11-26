/* 0x08979FAC — matches GCC 3.3.3 PSP build (tools/gcc33) -O2 -G0 -mabi=eabi -mlong32 -mgp32 -mno-abicalls -mips2 -mgas -msplit-addresses -mtune=r4000 -msingle-float. */
int func_08979FAC(unsigned a, unsigned b){ return (a & 0x70000) != 0 || (b & 0x70000) != 0; }
