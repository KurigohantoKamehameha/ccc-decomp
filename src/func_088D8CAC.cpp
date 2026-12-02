struct S1;
struct S1 { char pad0[0x64]; unsigned char f64; };
extern "C" S1* func_088D98B8();
extern "C" void func_088D8CAC(void){ S1* r0 = func_088D98B8(); if (r0 == 0) { return; } r0->f64 = 0x1; return; }
