struct S1;
struct S1 { char pad0[0x98]; int f98; int f9C; int fA0; int fA4; };
extern "C" void Title_StartFade(S1* p0, int p1, int p2, int p3){ p0->fA0 = p1; p0->fA4 = p2; p0->f98 = 0; p0->f9C = p3; }
