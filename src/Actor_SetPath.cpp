struct S1;
struct S1 { char pad0[0x344]; int f344; char pad348[0x58]; int f3A0; int f3A4; int f3A8; };
extern "C" int Field_FindPoint(int);
extern "C" int Actor_SetPath(S1* p0, int p1){ p0->f3A4 = 0; p0->f3A8 = -1; int r0 = Field_FindPoint(p1); p0->f3A0 = r0; p0->f344 = (p0->f344 & -5); return r0; }
