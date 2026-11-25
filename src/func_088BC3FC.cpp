/* 0x088BC3FC — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0xCCE]; short fCCE; short fCD0; };
extern "C" S1 D_08AF5E18;
extern "C" int func_08804688(int, int);
extern "C" int func_088BC3FC(void){ int r0 = func_08804688(D_08AF5E18.fCCE, D_08AF5E18.fCD0); return r0; }
