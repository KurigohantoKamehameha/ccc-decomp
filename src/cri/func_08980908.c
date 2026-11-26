/* 0x08980908 — matches GCC 3.3.3 PSP build (tools/gcc33) -O2 -G0 -mabi=eabi -mlong32 -mgp32 -mno-abicalls -mips2 -mgas -msplit-addresses -mtune=r4000 -msingle-float. */
extern volatile int D_08AF254C, D_08AF2548; void func_08984CA0(int);
int func_08980908(void){ D_08AF254C = 0; if (D_08AF2548 != 0) { func_08984CA0(D_08AF2548); D_08AF2548 = 0; } return 0; }
