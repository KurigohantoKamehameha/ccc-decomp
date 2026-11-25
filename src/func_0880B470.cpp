/* 0x0880B470 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0xA18]; unsigned char fA18; };
extern "C" char D_089A826C[];
extern "C" int func_088FD8D0(void*, void*, int);
extern "C" void func_0880B470(S1* p0, int p1){ p0->fA18 = ((unsigned int)(p1 ^ 0x1) < 1); if (!(p0->fA18 == 0)) { func_088FD8D0(((char*)p0 + 1008), (&D_089A826C), 0); } return; }
