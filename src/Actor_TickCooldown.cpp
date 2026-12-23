struct S1;
struct S1 { char pad0[0x1BE0]; unsigned short f1BE0; };
extern "C" void Actor_TickCooldown(S1* p0){ if (p0->f1BE0 <= 0) { return; } p0->f1BE0 = (p0->f1BE0 - 1); if (p0->f1BE0 > 0) { return; } p0->f1BE0 = 0; return; }
