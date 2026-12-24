extern "C" float __builtin_allegrex_abs_s(float);
extern "C" float Angle_Diff(float, float);

extern "C" float Angle_AbsDiff(float a, float b)
{
    return __builtin_allegrex_abs_s(Angle_Diff(a, b));
}
