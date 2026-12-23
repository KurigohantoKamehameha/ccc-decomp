struct S1;
struct S1 { char pad0[0x4]; int f4; int f8; };
extern "C" void ActorCallback_Set(S1* p0, int p1, int p2){ p0->f4 = p1; p0->f8 = p2; }
