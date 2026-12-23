typedef int s32;
void PaletteAnim_Apply(void *);
void PaletteAnim_Restore(void *);
void Model_DrawSorted(void *);
void func_08809250(s32 arg0)
{
  s32 var_s1_2;
  s32 var_s2;
  void *var_s0;
  void *var_s1;
  var_s2 = 0;
  var_s1_2 = arg0;
  var_s1 = var_s1_2 + 0xAE0;
  do
  {
    PaletteAnim_Apply(var_s1);
    var_s2 += 1;
    var_s1 += 0x420;
  }
  while (var_s2 < 4);
  Model_DrawSorted(arg0 + 0x3F0);
  var_s1_2 = 0;
  var_s0 = arg0 + 0xAE0;
  do
  {
    PaletteAnim_Restore(var_s0);
    var_s1_2 += 1;
    var_s0 += 0x420;
  }
  while (var_s1_2 < 4);
}
