struct S1;
struct S1 { char pad0[0x4]; int f4; };
extern "C" int LookAt_ReadHeadPose(S1*, int);
extern "C" int LookAt_ResetTurns(S1*);
extern "C" int LookAt_ReadBodyYaw(S1*);
extern "C" int LookAt_SyncToPose(S1* p0){ LookAt_ReadHeadPose(p0, p0->f4); LookAt_ResetTurns(p0); int r2 = LookAt_ReadBodyYaw(p0); return r2; }
