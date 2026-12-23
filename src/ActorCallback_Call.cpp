struct S1;
struct S1 { char pad0[0x4]; int f4; int f8; };
extern "C" void ActorCallback_Call(S1* p0, int p1, int p2, int p3, int p4){ if (!(p0->f8 == 0)) { ((int (*)(int, int, int, int, int, int, int, int))(p0->f8))(p0->f4, p1, p2, p3, p4, p0->f8, p3, p4); } return; }
