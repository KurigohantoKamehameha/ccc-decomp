/* 0x08824074 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Straight-line function, drafted by tools/translate.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0xCD6]; short fCD6; short fCD8; };
extern "C" S1 D_08AF5E18;
extern "C" void func_08824074(void){ D_08AF5E18.fCD8 = D_08AF5E18.fCD6; }
