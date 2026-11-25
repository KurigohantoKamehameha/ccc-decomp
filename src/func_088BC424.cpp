/* 0x088BC424 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0xCD2]; short fCD2; short fCD4; };
extern "C" S1 D_08AF5E18;
extern "C" int func_08804688(int, int);
extern "C" int func_088BC424(void){ int r0 = func_08804688(D_08AF5E18.fCD2, D_08AF5E18.fCD4); return r0; }
