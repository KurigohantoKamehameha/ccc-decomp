/* 0x08807620 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0x1C]; short f1C; short f1E; };
extern "C" char D_089A7B34[];
extern "C" S1 D_08AF5E18;
extern "C" int func_08820E00(void*);
extern "C" int func_0880B550(int, int, int);
extern "C" void func_08807620(int p0, int p1){ int r0 = func_08820E00((&D_089A7B34)); if (!(r0 == 0)) { func_0880B550(r0, p0, p1); } D_08AF5E18.f1C = p0; D_08AF5E18.f1E = p1; return; }
