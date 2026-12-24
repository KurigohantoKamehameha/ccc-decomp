extern "C" float Vfpu_Cosf(float);
extern "C" float Vfpu_Sinf(float);

extern "C" void Gfx_RotatePoint(float *x, float *y, float t)
{
    float c = Vfpu_Cosf(t);
    float s = Vfpu_Sinf(t);
    float nx = *x * c - *y * s;
    float ny = *x * s + *y * c;
    *x = nx;
    *y = ny;
}
