struct Bone;
extern "C" float Mat4_GetYaw(int);

extern "C" float LookAt_GetMatrixYawDeg(Bone *t, int a)
{
    return Mat4_GetYaw(a) * 57.29578f;
}
