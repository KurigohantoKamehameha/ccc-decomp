struct S1;
struct S1 { char pad0[0x4]; int f4; };
extern "C" S1* func_0881E5A4();
extern "C" int TexBank_Free(int);
extern "C" void func_0881E7B0(void){ S1* r0 = func_0881E5A4(); if (r0 == 0) { return; } TexBank_Free(r0->f4); return; }
