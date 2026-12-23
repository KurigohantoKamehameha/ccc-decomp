struct S1;
struct S1 { int f0; char pad4[0x1BC]; int f1C0; };
extern "C" int Event_RequestPaks(int);
extern "C" int Event_StartLoad(S1* p0){ int r0 = Event_RequestPaks(p0->f1C0); p0->f0 = 0x1; return r0; }
