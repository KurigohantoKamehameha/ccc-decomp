/* 0x088C0228 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0xC0]; int fC0; };
extern "C" char D_089BBBE0[];
extern "C" int func_089A437C(void*, void*, int);
extern "C" void func_088C0228(S1* p0){ if (!(p0->fC0 != 0)) { func_089A437C(((char*)p0 + 176), (&D_089BBBE0), 0); } return; }
