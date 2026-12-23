extern "C" {

typedef int s32;
typedef signed char s8;
typedef float f32;
void ScrollBar_ScrollDown(void *arg0, s32 arg1)
{
  f32 temp_f12;
  f32 new_var;
  f32 temp_f13;
  temp_f12 = *((f32 *) (((s8 *) arg0) + 0x20));
  temp_f13 = (*((f32 *) (((s8 *) arg0) + 0x24))) + (((f32) arg1) * (*((f32 *) (((s8 *) arg0) + 0x18))));
  *((f32 *) (((s8 *) arg0) + 0x24)) = temp_f13;
  new_var = temp_f13;
  if (!(new_var <= temp_f12))
  {
    *((f32 *) (((s8 *) arg0) + 0x24)) = temp_f12;
  }
}

}
