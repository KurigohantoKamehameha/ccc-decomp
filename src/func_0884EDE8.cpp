/* 0x0884EDE8 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0x88C]; int f88C; int f890; int f894; };
extern "C" int func_088352CC();
extern "C" S1* func_0884C694();
extern "C" int func_08857F64(S1*);
extern "C" void func_0884EDE8(void){ func_088352CC(); S1* r1 = func_0884C694(); if (r1 == 0) { return; } r1->f88C = 0x1; r1->f890 = 0; r1->f894 = 0; func_08857F64(r1); r1->f88C = -1; r1->f890 = 0; r1->f894 = -1; return; }
