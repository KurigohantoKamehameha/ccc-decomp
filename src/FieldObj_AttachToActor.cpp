struct S1;
struct S1 { char pad0[0x160]; int f160; int f164; };
extern "C" S1* FieldObj_FindByName();
extern "C" void FieldObj_AttachToActor(int p0, int p1, int p2, int p3){ S1* r0 = FieldObj_FindByName(); if (r0 == 0) { return; } r0->f160 = p2; r0->f164 = p3; return; }
