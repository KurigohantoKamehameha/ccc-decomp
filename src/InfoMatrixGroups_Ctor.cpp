extern "C" {

typedef int s32;
typedef signed char s8;
typedef float f32;
typedef s32 M2C_UNK;
void *InfoMatrixRules_Ctor(void *);
M2C_UNK memset(void *, M2C_UNK, M2C_UNK);
void *InfoMatrixGroups_Ctor(void *arg0)
{
  float new_var;
  *((s32 *) (((s8 *) arg0) + 0x8C)) = 0;
  *((s32 *) (((s8 *) arg0) + 0x210)) = 0;
  *((f32 *) (((s8 *) arg0) + 0x214)) = 0.0f;
  *((f32 *) (((s8 *) arg0) + 0x218)) = 0.0f;
  InfoMatrixRules_Ctor((void *) (((s8 *) arg0) + 0x224));
  memset(arg0, -1, 0x18);
  memset((void *) (((s8 *) arg0) + 0x18), -1, 0x18);
  memset((void *) (((s8 *) arg0) + 0x30), -1, 0x18);
  memset((void *) (((s8 *) arg0) - -0x4C), -1, 0x40);
  memset((void *) (((s8 *) arg0) + 0x90), -1, 0x180);
  new_var = 12.75f;
  *((s32 *) (((s8 *) arg0) + 0x48)) = -1;
  *((f32 *) (((s8 *) arg0) + 0x214)) = 255.0f;
  *((f32 *) (((s8 *) arg0) + 0x218)) = (f32) (-new_var);
  return arg0;
}

}
