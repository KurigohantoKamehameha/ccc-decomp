struct S1;
struct S1 { char pad0[0x1C0]; int f1C0; };
extern "C" int EventRes_AddActor(int, int, int, int);
extern "C" int EventRes_LoadPendingMotions(int);
extern "C" int Event_AddActor(S1* p0, int p1, int p2){ EventRes_AddActor(p0->f1C0, p1, p2, 0); int r1 = EventRes_LoadPendingMotions(p0->f1C0); return r1; }
