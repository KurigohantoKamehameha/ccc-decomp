extern "C" unsigned char Angle_IsNear(float, float, float);

extern "C" unsigned char Angle_IsFar(float a, float b, float tol)
{
    return !Angle_IsNear(a, b, tol);
}
