extern "C" {

extern float Angle_AbsDiff(void *, float, float);

extern unsigned char Angle_IsNear(void *a, float x, float y, float t)
{
    float new_var;
    new_var = Angle_AbsDiff(a, x, y);
    return new_var <= t;
}
}
