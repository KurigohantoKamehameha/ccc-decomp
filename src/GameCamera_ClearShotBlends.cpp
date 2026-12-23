extern "C" {

typedef int s32;
typedef unsigned int u32;
typedef signed char s8;
typedef float f32;
void GameCamera_ClearShotBlends(void *arg0)
{
  u32 var_a1_2;
  int new_var;
  u32 var_a3;
  void *var_a0;
  void *var_a1;
  var_a0 = arg0;
  var_a3 = 0;
  new_var = -1;
  var_a1 = var_a0;
  do
  {
    *((s32 *) (((s8 *) var_a1) + 0x448)) = new_var;
    var_a3 += 1;
    var_a1 = (void *) (((s8 *) var_a1) + 4);
  }
  while (var_a3 < 8U);
  var_a1_2 = 0;
  do
  {
    *((f32 *) (((s8 *) var_a0) + 0x468)) = 0.25f;
    var_a1_2 += 1;
    var_a0 = (void *) (((s8 *) var_a0) + 4);
  }
  while (var_a1_2 < 8U);
}

}
