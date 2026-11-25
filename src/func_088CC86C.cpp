/* 0x088CC86C — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0xB4]; int fB4; };
extern "C" S1* D_08A29550;
extern "C" int func_088CC86C(void){ if (!(D_08A29550 == 0)) { return (D_08A29550->fB4 & 0x1); } return 0x1; }
