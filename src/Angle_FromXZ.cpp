extern "C" float func_089896DC(float, float);
extern "C" float Angle_ToDeg(float);

extern "C" float Angle_FromXZ(float a, float b, float c)
{
    return Angle_ToDeg(func_089896DC(a, c));
}
