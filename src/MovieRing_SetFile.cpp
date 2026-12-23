struct S1;
struct S1 { int f0; int f4; };
extern "C" int MovieRing_SetFile(S1* p0, int p1){ p0->f4 = 0x1; p0->f0 = p1; return 0; }
