extern "C" float Vec3_GetYaw(void *);
extern "C" float Angle_AbsDiffRad(float, float);

extern "C" float Vec3_YawDiff(void *a, void *b)
{
    float x = Vec3_GetYaw(a);
    return Angle_AbsDiffRad(x, Vec3_GetYaw(b));
}
