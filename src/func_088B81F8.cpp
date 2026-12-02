struct S1;
struct S1 { char pad0[0xD0]; int fD0; };
extern "C" S1* func_088B8990();
extern "C" void func_088B81F8(int p0, int p1){ S1* r0 = func_088B8990(); if (r0 != 0) { r0->fD0 = p1; return; } return; }
