struct Vec3WA;
extern "C" float Vec3_GetPitch(void *);
extern "C" float Angle_AbsDiffRad(float, float);

extern "C" float Vec3_PitchDiff(Vec3WA *a, Vec3WA *b)
{
    float x = Vec3_GetPitch(a);
    return Angle_AbsDiffRad(x, Vec3_GetPitch(b));
}
