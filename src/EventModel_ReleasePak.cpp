struct S1;
struct S1 { char pad0[0x34]; unsigned char f34; };
extern "C" int EventModel_FreePak();
extern "C" int EventModel_ReleasePak(S1* p0){ int r0 = EventModel_FreePak(); p0->f34 = 0x1; return r0; }
