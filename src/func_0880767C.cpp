/* 0x0880767C — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0x20]; short f20; short f22; };
extern "C" char D_089A7B34[];
extern "C" S1 D_08AF5E18;
extern "C" int func_08820E00(void*);
extern "C" int func_0880B55C(int, int, int);
extern "C" void func_0880767C(int p0, int p1){ int r0 = func_08820E00((&D_089A7B34)); if (!(r0 == 0)) { func_0880B55C(r0, p0, p1); } D_08AF5E18.f20 = p0; D_08AF5E18.f22 = p1; return; }
