struct S1;
struct S1 { char pad0[0x48]; int f48; };
extern "C" int func_0890DA38();
extern "C" int func_08957F94(S1* p0){ int r0 = func_0890DA38(); if (r0 != 0) { return 0; } p0->f48 = 0; return 0x1; }
