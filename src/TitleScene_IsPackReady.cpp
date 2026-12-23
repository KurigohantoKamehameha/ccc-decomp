struct S1;
struct S1 { char pad0[0x48]; int f48; };
extern "C" int Pak_PendingCount();
extern "C" int TitleScene_IsPackReady(S1* p0){ int r0 = Pak_PendingCount(); if (r0 != 0) { return 0; } p0->f48 = 0; return 0x1; }
