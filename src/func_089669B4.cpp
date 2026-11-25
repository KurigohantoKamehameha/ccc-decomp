/* 0x089669B4 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
extern "C" int D_08A2B618;
extern "C" char D_08B6CE40[];
extern "C" int func_088E418C(void*);
extern "C" int func_088E40FC(int);
extern "C" void func_089669B4(void){ if (D_08A2B618 == 0) { return; } func_088E418C((&D_08B6CE40)); func_088E40FC(D_08A2B618); D_08A2B618 = 0; return; }
