typedef int s32;
typedef signed char s8;
typedef s32 M2C_UNK;
void Actor_UpdateHiShape(void *, int);
void Model_SetMaterialTexture(void *, int, void *);
void Model_ResetMaterialTexture(void *, int);
extern M2C_UNK D_089A8260;
extern M2C_UNK D_089A8264;
void Actor_UpdateMouth(void *arg0)
{
  s32 temp_a0;
  s32 temp_s3;
  s32 var_a0;
  void *temp_s2;
  temp_s3 = *((s32 *) (((s8 *) arg0) + 0x9B4));
  temp_s2 = (void *) (((s8 *) arg0) + 0x3F0);
  if ((temp_s3 >= 0) && (temp_s3 < (*((s32 *) (((s8 *) arg0) + 0x9A8)))))
  {
    Model_SetMaterialTexture(temp_s2, (s32) (&D_089A8260), (*((s32 *) (((s8 *) arg0) + 0x9AC))) + (temp_s3 * 0x18));
    var_a0 = 1;
    if (temp_s3 != 0)
    {
      var_a0 = 0;
    }
    Actor_UpdateHiShape(arg0, var_a0);
  }
  temp_a0 = *((s32 *) (((s8 *) arg0) + 0x9D4));
  if ((temp_a0 >= 0) && (temp_a0 < (*((s32 *) (((s8 *) arg0) + 0x9C8)))))
  {
 do { Model_SetMaterialTexture(temp_s2, (s32) (&D_089A8264), (*((s32 *) (((s8 *) arg0) + 0x9CC))) + (temp_a0 * 0x18)); } while (0);
    return;
  }
  Model_ResetMaterialTexture(temp_s2, (s32) (&D_089A8264));
}
