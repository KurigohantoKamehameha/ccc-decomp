struct S1;
struct S1 { int f0; };
extern "C" int sceUmdGetDriveStat();
extern "C" int func_0897A0A8(S1* p0){ p0->f0 = 0; int r0 = sceUmdGetDriveStat(); return r0; }
