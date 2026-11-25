/* 0x0884E32C — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0x404]; int f404; };
extern "C" int D_08A29AA0;
extern "C" int func_08912D28(int, int);
extern "C" int func_0884E32C(S1* p0){ if (!(p0->f404 == -1)) { int r0 = func_08912D28(D_08A29AA0, 0x1); if (r0 != 0) { return 0x1; } p0->f404 = -1; return 0; } return 0; }
