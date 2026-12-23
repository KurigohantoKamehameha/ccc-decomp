struct S1;
struct S1 { int f0; char pad4[0x1BC]; int f1C0; };
extern "C" int Event_RefreshCharaPaks(int);
extern "C" int Event_RefreshPaks(S1* p0){ int r0 = Event_RefreshCharaPaks(p0->f1C0); if (r0 == 0) { return r0; } p0->f0 = 0x2; return r0; }
