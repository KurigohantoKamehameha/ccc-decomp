extern "C" {

typedef signed char s8;
typedef float f32;
float func_08999498(float);
void func_0891A0D0(void *arg0, void *arg1)
{
  f32 new_var2;
  f32 temp_f12;
  f32 new_var;
  f32 temp_f13;
  f32 var_f13;
  temp_f12 = *((f32 *) (((s8 *) arg0) + 0));
  temp_f13 = *((f32 *) (((s8 *) arg0) + 8));
  var_f13 = func_08999498((temp_f12 * temp_f12) + (temp_f13 * temp_f13));
  if (var_f13 != 0.0f)
  {
    var_f13 = 1.0f / var_f13;
  }
  new_var2 = (f32) ((*((f32 *) (((s8 *) arg0) + 0))) * var_f13);
  new_var = (f32) ((*((f32 *) (((s8 *) arg0) + 8))) * var_f13);
  *((f32 *) (((s8 *) arg1) + 4)) = 0.0f;
 *((f32 *) (((s8 *) arg1) + 0)) = new_var2; *((f32 *) (((s8 *) arg1) + 8)) = new_var;
}

}
