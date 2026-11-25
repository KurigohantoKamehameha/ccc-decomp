/* 0x088C485C — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0x4C]; int f4C; };
extern "C" S1* D_08A29438;
extern "C" void func_088C485C(void){ if (D_08A29438 == 0) { return; } D_08A29438->f4C = (D_08A29438->f4C | 0x2); return; }
