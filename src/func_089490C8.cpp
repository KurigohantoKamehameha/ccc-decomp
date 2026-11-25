/* 0x089490C8 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0x1A4]; int f1A4; char pad1A8[0x96]; short f23E; };
extern "C" int func_0894D86C(int);
extern "C" int func_08948460(int);
extern "C" void func_089490C8(S1* p0){ func_0894D86C(p0->f23E); if (p0->f1A4 == 0) { return; } func_08948460(p0->f1A4); return; }
