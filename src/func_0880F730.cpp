/* 0x0880F730 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { int f0; int f4; int f8; };
extern "C" char func_0890A720[];
extern "C" char func_0899FD28[];
extern "C" int func_08988788(int, int, int, void*, void*, int);
extern "C" void func_0880F730(S1* p0){ if (!(p0->f4 == 0)) { func_08988788(p0->f4, -1, 0xC, (&func_0890A720), (&func_0899FD28), 0); p0->f4 = 0; } p0->f8 = 0; p0->f0 = 0; return; }
