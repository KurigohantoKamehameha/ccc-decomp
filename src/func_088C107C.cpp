/* 0x088C107C — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0x48]; int f48; };
extern "C" S1* D_08A29408;
extern "C" int func_088E5CC8(int, int, int, int);
extern "C" void func_088C107C(void){ if (D_08A29408 == 0) { return; } func_088E5CC8(D_08A29408->f48, -1, 0x3, 0); return; }
