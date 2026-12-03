extern "C" {

typedef int s32;
typedef unsigned int u32;
typedef short s16;
typedef unsigned short u16;
typedef signed char s8;
typedef unsigned char u8;
typedef float f32;
typedef double f64;
typedef long long s64;
typedef unsigned long long u64;
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
extern M2C_UNK D_08AF5E18;
void func_088C2848(void *arg0)
{
  f32 var_f13;
  f32 var_f13_2;
  f32 var_f13_3;
  void *temp_a1;
  void *temp_a3;
  temp_a1 = *((void **) (((s8 *) (*((void **) (((s8 *) arg0) + 0x48)))) + 4));
  temp_a3 = *((void **) (((s8 *) temp_a1) + 0x50));
  if ((*((s32 *) (((s8 *) (&D_08AF5E18)) + 0xEF8))) <= 0)
  {
    var_f13 = 0.0f;
  }
  else
  {
    var_f13 = ((f32) (*((s32 *) (((s8 *) (&D_08AF5E18)) + 0xF00)))) / ((f32) (*((s32 *) (((s8 *) (&D_08AF5E18)) + 0xEF8))));
  }
  *((f32 *) (((s8 *) (*((void **) (((s8 *) (*((void **) (((s8 *) (*((void **) (((s8 *) arg0) + 0x48)))) + 4)))) + 0x88)))) + 0xF94)) = (f32) (var_f13 * 100.0f);
  *((f32 *) (((s8 *) temp_a3) + 0x1AC)) = (f32) ((*((f32 *) (((s8 *) temp_a3) + 0x1AC))) * var_f13);
  if ((*((s32 *) (((s8 *) (&D_08AF5E18)) + 0xEFC))) != 0)
  {
    if ((*((s32 *) (((s8 *) (&D_08AF5E18)) + 0xEFC))) <= 0)
    {
      var_f13_2 = 0.0f;
    }
    else
    {
      var_f13_2 = ((f32) (*((s32 *) (((s8 *) (&D_08AF5E18)) + 0xF04)))) / ((f32) (*((s32 *) (((s8 *) (&D_08AF5E18)) + 0xEFC))));
    }
    *((f32 *) (((s8 *) (*((void **) (((s8 *) (*((void **) (((s8 *) (*((void **) (((s8 *) arg0) + 0x48)))) + 4)))) + 0x88)))) + 0x1174)) = (f32) (var_f13_2 * 100.0f);
    *((f32 *) (((s8 *) temp_a3) + 0x1E0)) = (f32) ((*((f32 *) (((s8 *) temp_a3) + 0x1E0))) * var_f13_2);
  }
  if ((*((s16 *) (((s8 *) (&D_08AF5E18)) + 0xCD6))) != 0)
  {
    if ((*((s16 *) (((s8 *) (&D_08AF5E18)) + 0xCD6))) <= 0)
    {
      var_f13_3 = 0.0f;
    }
    else
    {
      var_f13_3 = ((f32) (*((s16 *) (((s8 *) (&D_08AF5E18)) + 0xCD8)))) / ((f32) (*((s16 *) (((s8 *) (&D_08AF5E18)) + 0xCD6))));
    }
    *((f32 *) (((s8 *) (*((void **) (((s8 *) (*((void **) (((s8 *) (*((void **) (((s8 *) arg0) + 0x48)))) + 4)))) + 0x88)))) + 0x1354)) = (f32) (var_f13_3 * 100.0f);
    *((f32 *) (((s8 *) temp_a3) + 0x214)) = (f32) ((*((f32 *) (((s8 *) temp_a3) + 0x214))) * var_f13_3);
  }
}

}
