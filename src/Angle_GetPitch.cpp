extern "C" float Angle_GetLength(float, float, float);
extern "C" float Angle_ToDeg(float);
extern "C" float asinf(float);

extern "C" float Angle_GetPitch(float x, float y, float z)
{
    float l = Angle_GetLength(x, y, z);
    if (l == 0.0f)
        return 0.0f;
    float c = y / l;
    if (c >= 1.0f)
        c = 1.0f;
    else if (c <= -1.0f)
        c = -1.0f;
    return Angle_ToDeg(asinf(-c));
}
