struct S1;
struct S1 { char pad0[0x5A0]; int f5A0; };
extern "C" int Install_QueryStatus(S1*, int);
extern "C" int Install_IsInstalled(S1* p0){ if (p0->f5A0 < 0) { return 0; } int r0 = Install_QueryStatus(p0, p0->f5A0); if (r0 != 0) { return 0; } return 0x1; }
