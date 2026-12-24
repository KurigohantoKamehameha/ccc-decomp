extern "C" float Vec3_GetYaw(void *);
extern "C" float Angle_AbsDiffRad(float, float);

extern "C" float Vec3_YawDiff(const void *a, const void *b)
{
    float x = Vec3_GetYaw((void *)a);
    return Angle_AbsDiffRad(x, Vec3_GetYaw((void *)b));
}
