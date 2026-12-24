extern "C" int LookAt_IsMotionAllowed();
extern "C" int LookAt_IsBodyAllowed(int);
extern "C" int LookAt_ReadBodyYaw(int);
extern "C" void LookAt_SyncBody(int p0)
{
    int r0 = LookAt_IsMotionAllowed();
    if (r0 == 0) {
        return;
    }
    int r1 = LookAt_IsBodyAllowed(p0);
    if (r1 == 0) {
        return;
    }
    LookAt_ReadBodyYaw(p0);
}
