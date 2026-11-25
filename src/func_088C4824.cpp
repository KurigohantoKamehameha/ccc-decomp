/* 0x088C4824 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0x54]; int f54; };
extern "C" S1* D_08A29438;
extern "C" int func_088C4824(void){ if (D_08A29438 == 0) { return 0x1; } if (D_08A29438->f54 != 0xA) { return 0; } return 0x1; }
