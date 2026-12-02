struct S1;
struct S1 { char pad0[0x8]; int f8; int fC; };
extern "C" int g_Sound;
extern "C" int func_08912FF4(int, int);
extern "C" int func_08913094(int, int);
extern "C" int func_08895094(int p0, S1* p1){ func_08912FF4(g_Sound, ((p1->f8 & 0xFF) & 0xFF)); int r1 = func_08913094(g_Sound, ((p1->fC & 0xFF) & 0xFF)); return r1; }
