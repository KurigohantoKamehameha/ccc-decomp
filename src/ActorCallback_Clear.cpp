struct S1;
struct S1 { char pad0[0x4]; int f4; int f8; };
extern "C" void ActorCallback_Clear(S1* p0){ p0->f8 = 0; p0->f4 = 0; }
