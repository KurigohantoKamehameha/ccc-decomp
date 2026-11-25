/* 0x088CC804 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0xBC]; int fBC; };
extern "C" S1* D_08A29550;
extern "C" void func_088CC804(int p0){ if (D_08A29550 != 0) { D_08A29550->fBC = p0; return; } return; }
