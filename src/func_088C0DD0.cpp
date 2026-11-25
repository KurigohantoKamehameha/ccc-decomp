/* 0x088C0DD0 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0x15C]; int f15C; };
extern "C" S1* D_08A29408;
extern "C" void func_088C0DD0(void){ if (D_08A29408 == 0) { return; } D_08A29408->f15C = (D_08A29408->f15C | 0x1); return; }
