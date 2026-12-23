struct S1;
struct S1 { char pad0[0x4]; int f4; char pad8[0x278]; int f280; };
extern "C" int LookAt_ReadHeadPose(S1*, int);
extern "C" int LookAt_ResetTurns(S1*);
extern "C" int LookAt_ReadBodyYaw(S1*);
extern "C" void LookAt_ApplyPendingSync(S1* p0){ if (!((p0->f280 & 0x10) == 0)) { if (!(p0->f4 == 0)) { LookAt_ReadHeadPose(p0, p0->f4); LookAt_ResetTurns(p0); LookAt_ReadBodyYaw(p0); } p0->f280 = (p0->f280 & -17); } return; }
