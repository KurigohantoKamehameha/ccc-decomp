/* 0x0894E1C8 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
extern "C" char D_08AF08FC[];
extern "C" int D_08B6C970;
extern "C" int func_08999D20(void*, int, int);
extern "C" int func_089479AC(int);
extern "C" int func_0894E1C8(void){ func_08999D20((&D_08AF08FC), 0, 0x3A0); D_08B6C970 = 0; int r1 = func_089479AC(0xBE80); D_08B6C970 = r1; return r1; }
