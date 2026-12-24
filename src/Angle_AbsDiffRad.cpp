extern "C" {


float Angle_AbsDiffRad(float arg0, float arg1)
{
    float temp_f0;
    float temp_f14;
    float temp_f15;
    float new_var[2];
    float var_f16;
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
