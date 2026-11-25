/* 0x0894E474 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0xF]; unsigned char fF; };
extern "C" S1 D_08B6C970;
extern "C" int func_08952624(int);
extern "C" int func_08950F28(int);
extern "C" void func_0894E474(void){ if (!(D_08B6C970.fF > 0)) { if (!(D_08B6C970.fF < 0)) { func_08950F28(D_08B6C970.fF); return; } return; } if (!((D_08B6C970.fF < 2) == 0)) { func_08952624((D_08B6C970.fF < 2)); return; } return; }
