extern "C" {

typedef int s32;
typedef signed char s8;
typedef unsigned char u8;
typedef float f32;
s32 LookAt_IsActive(void *arg0)
{
  s32 temp_a1;
  s32 temp_a3;
  s32 var_a2;
  ;
  var_a2 = 0;
  if ((((((*((s32 *) (((s8 *) arg0) + 0x220))) != (-1)) && ((*((u8 *) (((s8 *) arg0) + 0x23E))) != 1)) && ((*((u8 *) (((s8 *) arg0) + 0x240))) != 1)) && (((temp_a3 = *((s32 *) (((s8 *) (*((void **) (((s8 *) arg0) + 8)))) + 0x14)), (temp_a3 < 0x39) != 0)) || (temp_a3 >= 0x98))) && ((((*((f32 *) (((s8 *) arg0) + 0x10))) != 0.0f) || ((*((f32 *) (((s8 *) arg0) + 0x40))) != 0.0f)) || ((*((s32 *) (((s8 *) arg0) + 0x220))) != 3)))
  {
    var_a2 = 1;
  }
  return var_a2 & 0xFF;
}

}
