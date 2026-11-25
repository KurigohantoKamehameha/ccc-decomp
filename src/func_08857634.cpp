/* 0x08857634 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0x748]; int f748; };
extern "C" int func_088B6B50(void*, int, int, int);
extern "C" int func_088B8F00(void*);
extern "C" int func_08857634(S1* p0){ p0->f748 = 0x2; func_088B6B50(((char*)p0 + 480), 0x15, 0x1, 0); int r1 = func_088B8F00(((char*)p0 + 480)); return r1; }
