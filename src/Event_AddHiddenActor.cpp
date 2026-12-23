struct S1;
struct S2;
struct S1 { char pad0[0x88]; int f88[20]; int fD8; };
struct S2 { char pad0[0xC]; int fC; };
extern "C" void Event_AddHiddenActor(S1* p0, S2* p1){ if ((p0->fD8 < 20) == 0) { return; } p0->f88[p0->fD8] = p1->fC; p0->fD8 = (p0->fD8 + 1); return; }
