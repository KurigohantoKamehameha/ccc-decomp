extern "C" {

typedef float f32;

f32 Angle_AbsDiffRad(f32 arg0, f32 arg1)
{
    f32 temp_f0;
    f32 temp_f14;
    f32 temp_f15;
    f32 new_var[2];
    f32 var_f16;
    temp_f15 = (arg0 + 3.1415927f) - (arg1 + 3.1415927f);
    temp_f14 = temp_f15 + 6.2831855f;
    new_var[0] = temp_f15;
    temp_f0 = temp_f15 - 6.2831855f;
    if (new_var[0] < 0.0f) {
        new_var[0] = -temp_f15;
    }
    var_f16 = temp_f14;
    if (var_f16 < 0.0f) {
        var_f16 = -temp_f14;
    }
    new_var[1] = temp_f0;
    if (new_var[1] < 0.0f) {
        new_var[1] = -temp_f0;
    }
    if ((!(new_var[0] < var_f16)) || (!(new_var[0] < new_var[1]))) {
        if (var_f16 < new_var[1]) {
            return temp_f14;
        }
        return temp_f0;
    }
    return temp_f15;
}
}
