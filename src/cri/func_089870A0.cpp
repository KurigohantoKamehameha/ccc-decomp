struct S1;
struct S1 { char pad0[0x4]; int f4; int f8; };
extern "C" int func_089870A0(S1* p0){ int r0 = ((int (*)(int))(p0->f4))(p0->f8); return r0; }
