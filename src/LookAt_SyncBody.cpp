extern "C" int LookAt_IsMotionAllowed();
extern "C" int LookAt_IsBodyAllowed(int);
extern "C" int LookAt_ReadBodyYaw(int);

extern "C" void LookAt_SyncBody(int motion)
{
    int r0 = LookAt_IsMotionAllowed();
    if (r0 == 0) {
        return;
    }
    int r1 = LookAt_IsBodyAllowed(motion);
    if (r1 == 0) {
        return;
    }
    LookAt_ReadBodyYaw(motion);
}
