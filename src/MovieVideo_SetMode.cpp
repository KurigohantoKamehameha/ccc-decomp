struct S1;
struct S1 { char pad0[0x28]; int f28; };
extern "C" int MovieVideo_SetMode(S1* p0, int p1){ p0->f28 = p1; return 0; }
