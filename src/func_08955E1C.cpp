/* 0x08955E1C — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S2;
struct S1;
struct S2 { char pad0[0x1C]; unsigned short f1C; };
struct S1 { char pad0[0x160]; int f160; int f164; };
extern "C" int func_08955D60();
extern "C" S1* func_089557F0(int, int, int, S2*, int);
extern "C" void* func_08955E1C(int p0, int p1, S2* p2, int p3){ int r0 = func_08955D60(); S1* r1 = func_089557F0(r0, p0, p1, p2, p3); if (r1 == 0) { return r1; } r1->f160 = -1; r1->f164 = -1; p2->f1C = (p2->f1C + 1); return r1; }
