struct S1;
struct S1 { char pad0[0xC]; int owner; };
extern "C" int FieldTrigger_GetCurrent();
extern "C" S1* AreaShape_FindByShape(int);
extern "C" int FieldTrigger_GetCurrentActor(void){ int r0 = FieldTrigger_GetCurrent(); if (r0 == 0) { return 0; } S1* r1 = AreaShape_FindByShape(r0); if (r1 == 0) { return 0; } return r1->owner; }
