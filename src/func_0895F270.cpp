struct S1;
struct S1 { char pad0[0xC]; int fC; };
extern "C" int func_08814C94();
extern "C" int func_08968354(int);
extern "C" int func_0895DE40(int);
extern "C" void func_0895F270(S1* p0){ int r0 = func_08814C94(); if (r0 == 0) { return; } if (p0->fC == 0) { return; } int r1 = func_08968354(0x8000); if (r1 != 0) { return; } func_0895DE40(0); return; }
