struct S1;
struct S1 { char pad0[0xC]; int fC; int f10; int f14; };
extern "C" int D_08AEFDC0;
extern "C" int D_08AEFDC4;
extern "C" int MovieAudio_Reset(S1* p0){ D_08AEFDC0 = 0; D_08AEFDC4 = 0; p0->fC = 0; p0->f10 = 0; p0->f14 = 0; return 0; }
