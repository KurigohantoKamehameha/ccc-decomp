struct S1;
struct S1 { char pad0[0x5A0]; int f5A0; };
extern "C" int sceUtilityGamedataInstallInitStart();
extern "C" int Install_Start(S1* p0){ int r0 = sceUtilityGamedataInstallInitStart(); if (r0 != 0) { return 0; } p0->f5A0 = 0; return 0x1; }
