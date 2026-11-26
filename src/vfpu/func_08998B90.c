/* 0x08998B90 — matches GCC 3.3.3 PSP build (tools/gcc33) -O2 -G0 -mabi=eabi -mlong32 -mgp32 -mno-abicalls -mips2 -mgas -msplit-addresses -mtune=r4000 -msingle-float -frename-registers. */
typedef struct { float m[16]; } M4;
M4* func_08998B90(M4* d, const M4* s){ *d = *s; return d; }
