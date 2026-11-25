/* 0x08944EB0 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S2;
struct S1;
struct S2 { char pad0[0x8]; float f8; short fC; };
struct S1 { char pad0[0x8]; unsigned short f8; char padA[0x2]; float fC; };
extern "C" int func_089441E8(S2*);
extern "C" S1* func_089441FC(int, int, int);
extern "C" int func_08944210(S2*, int, int, float);
extern "C" void func_08944EB0(S2* p0, int p1){ func_089441E8(p0); if (p1 == 0) { return; } S1* r1 = func_089441FC(p1, 0x10, 0); p0->fC = r1->f8; p0->f8 = r1->fC; func_08944210(p0, p1, 0x10, r1->fC); return; }
