/* 0x08966970 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
extern "C" int D_08A2B618;
extern "C" char D_08B6CE40[];
extern "C" int func_088E4048(int, int);
extern "C" int func_088E418C(void*);
extern "C" void func_08966970(void){ if (D_08A2B618 != 0) { return; } int r0 = func_088E4048(0x20, 0xB); D_08A2B618 = r0; func_088E418C((&D_08B6CE40)); return; }
