struct S1;
struct S1 { char pad0[0xC]; int fC; };
extern "C" int CharaRes_AllReady();
extern "C" int Field_HasFlag(int);
extern "C" int func_0895DE40(int);
extern "C" void func_0895F270(S1* p0){ int r0 = CharaRes_AllReady(); if (r0 == 0) { return; } if (p0->fC == 0) { return; } int r1 = Field_HasFlag(0x8000); if (r1 != 0) { return; } func_0895DE40(0); return; }
