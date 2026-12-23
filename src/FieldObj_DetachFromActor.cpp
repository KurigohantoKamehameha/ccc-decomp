struct S1;
struct S1 { char pad0[0x160]; int f160; int f164; };
extern "C" S1* FieldObj_FindByName();
extern "C" void FieldObj_DetachFromActor(void){ S1* r0 = FieldObj_FindByName(); if (r0 == 0) { return; } r0->f160 = -1; r0->f164 = -1; return; }
