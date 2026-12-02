/* 0x0899FD74 — matches SNC 1.2.7503.0 -O2 CPP. */
struct S1;
struct S1 { int f0; int f4; };
extern "C" int func_08988760(int, int, int, int, int, int);
extern "C" int func_088E1B34(S1*);
extern "C" void func_0899FD74(S1* p0, int p1){ if (!(p0 == 0)) { if (!(p0->f0 == 0)) { func_08988760(p0->f0, -1, 0x50, 0, 0x1, 0); p0->f0 = 0; } p0->f4 = 0; if (!((p1 & 0x1) == 0)) { func_088E1B34(p0); } } return; }
