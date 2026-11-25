/* 0x088DF620 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0xF0]; int fF0; char padF4[0x2C]; signed char f120; };
extern "C" char D_089BDAD0[];
extern "C" char D_089BDB98[];
extern "C" int func_0898D68C(void*, void*);
extern "C" void func_088DF620(S1* p0){ if (!(p0->f120 == 0)) { int r0 = func_0898D68C((&D_089BDAD0), ((char*)p0 + 288)); if (!(r0 != 0)) { int r1 = func_0898D68C((&D_089BDB98), ((char*)p0 + 288)); if (!(r1 != 0)) { p0->fF0 = (p0->fF0 | 0x4); } } } return; }
