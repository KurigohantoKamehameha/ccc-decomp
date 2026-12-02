struct S1;
struct S1 { int f0; };
extern "C" S1* func_0895DFB8();
extern "C" int func_08961608(void){ S1* r0 = func_0895DFB8(); if (!(r0 == 0)) { return r0->f0; } return -1; }
