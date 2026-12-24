struct S1;
struct S1 { int slot; int actorId; char pad8[0x40]; int id; };
extern "C" S1* EventMotion_Ctor(S1* p0){ p0->slot = -1; p0->actorId = -1; p0->id = -1; return p0; }
