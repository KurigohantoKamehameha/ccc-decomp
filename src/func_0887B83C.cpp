/* 0x0887B83C — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S2;
struct S1 { char pad0[0x48]; S2* f48; char pad4C[0x4]; int f50; };
struct S2 { int f0; };
extern "C" S1* D_08A289C4;
extern "C" int func_0887B83C(void){ if (D_08A289C4 == 0) { return 0; } if (D_08A289C4->f50 != 0xA) { return 0; } if ((D_08A289C4->f48->f0 & 0x2) == 0) { return 0; } return 0x1; }
