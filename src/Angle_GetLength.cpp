extern "C" float sqrtf(float);

extern "C" float Angle_GetLength(float x, float y, float z)
{
    return sqrtf(x * x + y * y + z * z);
}
