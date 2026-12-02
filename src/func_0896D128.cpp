struct S1;
struct S2;
struct S1 { float f0; };
struct S2 { char pad0[0x104]; float f104; };
extern "C" int func_0896D128(S2* p0, S1* p1){ p0->f104 = p1->f0; return 0x1; }
