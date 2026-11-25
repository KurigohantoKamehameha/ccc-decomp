/* 0x088CDDB0 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0x120]; int f120; };
extern "C" char D_089BCDB8[];
extern "C" int func_089A48C0(void*, void*, int);
extern "C" void func_088CDDB0(S1* p0){ if (!(p0->f120 != 0)) { func_089A48C0(((char*)p0 + 272), (&D_089BCDB8), 0); } return; }
