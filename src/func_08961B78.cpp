struct S1;
struct S1 { char pad0[0xA0]; int fA0; };
extern "C" S1* func_0895DFB8();
extern "C" void func_08961B78(int p0){ S1* r0 = func_0895DFB8(); if (r0 != 0) { r0->fA0 = p0; return; } return; }
