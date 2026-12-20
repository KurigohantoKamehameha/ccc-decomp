struct S1;
struct S1 { char pad0[0x1C0]; int f1C0; };
extern "C" int func_0895B23C();
extern "C" int func_088DA618(int, int);
extern "C" int Event_ReleasePaks(int);
extern "C" int func_088D7DCC(S1* p0){ func_0895B23C(); func_088DA618(p0->f1C0, 0x1); int r2 = Event_ReleasePaks(p0->f1C0); return r2; }
