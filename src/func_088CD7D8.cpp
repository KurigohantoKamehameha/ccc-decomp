/* 0x088CD7D8 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0x5E8]; unsigned char f5E8; };
extern "C" S1* D_08B65650;
extern "C" int func_088CD7D8(void){ if (D_08B65650 == 0) { return 0; } return D_08B65650->f5E8; }
