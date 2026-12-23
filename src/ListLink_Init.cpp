struct S1;
struct S1 { char pad0[0x8]; int f8; };
extern "C" int ListLink_Ctor();
extern "C" void* ListLink_Init(S1* p0){ ListLink_Ctor(); p0->f8 = 0; return p0; }
