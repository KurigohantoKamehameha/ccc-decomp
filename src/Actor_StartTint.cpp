struct S1;
struct S1 { char pad0[0x1B60]; int f1B60; int f1B64; int f1B68; int f1B6C; int f1B70; };
extern "C" void Actor_StartTint(S1* p0, int p1, int p2, int p3, int p4){ p0->f1B60 = p1; p0->f1B64 = p2; p0->f1B68 = p3; p0->f1B70 = p4; p0->f1B6C = 0; }
