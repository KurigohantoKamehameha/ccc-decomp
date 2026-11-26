/* 0x08974488 — matches GCC 3.3.3 PSP build (tools/gcc33) -O2 -G0 -mabi=eabi -mlong32 -mgp32 -mno-abicalls -mips2 -mgas -msplit-addresses -mtune=r4000 -msingle-float. */
unsigned int func_08974488(unsigned int x){ if (x & 0x1F) x = (x & ~0x1Fu) + 0x20; return x; }
