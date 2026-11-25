/* 0x08840E80 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { int f0; char pad4[0x1124]; int f1128; };
extern "C" int func_08807764(int);
extern "C" int func_0893AAD4(int, int);
extern "C" int func_08843B68(S1*);
extern "C" int func_08840E80(S1* p0){ func_08807764(p0->f0); if (!(p0->f1128 == 0)) { func_0893AAD4(p0->f1128, 0x1); } int r2 = func_08843B68(p0); return r2; }
