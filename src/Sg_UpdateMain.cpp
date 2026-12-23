struct S1;
struct S1 { char pad0[0x36E0]; int f36E0; };
extern "C" int Sg_UpdateProfile(S1*, int);
extern "C" int Sg_UpdateSelect(S1*, int);
extern "C" void Sg_UpdateMain(S1* p0){ if (!(p0->f36E0 > 0)) { if (!(p0->f36E0 < 0)) { Sg_UpdateSelect(p0, p0->f36E0); return; } return; } if (!((p0->f36E0 < 2) == 0)) { Sg_UpdateProfile(p0, (p0->f36E0 < 2)); return; } return; }
