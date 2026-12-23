struct S1;
struct S1 { char pad0[0x1C0]; int f1C0; };
extern "C" int FieldEffect_DeleteEventEffects();
extern "C" int EventRes_ReleaseAll(int, int);
extern "C" int Event_ReleasePaks(int);
extern "C" int Event_ReleaseRes(S1* p0){ FieldEffect_DeleteEventEffects(); EventRes_ReleaseAll(p0->f1C0, 0x1); int r2 = Event_ReleasePaks(p0->f1C0); return r2; }
