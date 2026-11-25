/* 0x08857ABC — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
extern "C" unsigned char D_08A2868C;
extern "C" int D_08A28690;
extern "C" char D_08A2D734[];
extern "C" char D_089B16C0[];
extern "C" int func_0898C56C(void*, void*, int);
extern "C" void func_08857ABC(int p0, int p1){ if (!(p1 == 0)) { D_08A2868C = 0x1; D_08A28690 = 0; func_0898C56C((&D_08A2D734), (&D_089B16C0), p1); return; } D_08A2868C = 0; return; }
