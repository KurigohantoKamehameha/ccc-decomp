extern "C" {

typedef int s32;
typedef unsigned int u32;
typedef signed char s8;
typedef float f32;
typedef s32 M2C_UNK;
extern f32 g_DefaultTextSize;
extern M2C_UNK g_SgTextSize;
extern M2C_UNK g_SgFiles;
void Sg_StaticInit(void)
{
  M2C_UNK *new_var;
  M2C_UNK *var_a0;
  M2C_UNK *var_a1;
  u32 var_a1_2;
  u32 var_a2;
  var_a0 = &g_SgFiles;
  *((s32 *) (((s8 *) (&g_SgFiles)) + 0)) = 0;
  *((s32 *) (((s8 *) (&g_SgFiles)) + 4)) = 0;
  *((s32 *) (((s8 *) (&g_SgFiles)) + 8)) = 0;
  *((s32 *) (((s8 *) (&g_SgFiles)) + 0xC)) = 0;
  *((s32 *) (((s8 *) (&g_SgFiles)) + 0x10)) = 0;
  *((s32 *) (((s8 *) (&g_SgFiles)) + 0x14)) = 0;
  var_a2 = 0;
  var_a1 = &g_SgFiles;
  do
  {
    *((s32 *) (((s8 *) var_a1) + 0x18)) = 0;
    var_a2 += 1;
    var_a1 = (M2C_UNK *) (((s8 *) var_a1) + 4);
  }
  while (var_a2 < 5U);
  var_a1_2 = 0;
  do
  {
    *((s32 *) (((s8 *) var_a0) + 0x2C)) = 0;
    var_a1_2 += 1;
    var_a0 = (M2C_UNK *) (((s8 *) var_a0) + 4);
  }
  while (var_a1_2 < 5U);
  new_var = &g_SgTextSize;
  *((f32 *) (((s8 *) (&g_SgTextSize)) + 0)) = (f32) g_DefaultTextSize;
  *((f32 *) (((s8 *) new_var) + 4)) = (f32) g_DefaultTextSize;
}

}
