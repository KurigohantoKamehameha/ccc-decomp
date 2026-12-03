extern "C" {

typedef int s32;
typedef signed char s8;
typedef s32 M2C_UNK;
int func_088270A0(void *);
M2C_UNK func_088271B0(void *, M2C_UNK);
extern M2C_UNK D_FFF7FFF7;
void func_088178F0(void *arg0, s32 arg1, s32 arg2)
{
  int new_var;
  s32 *temp_a3;
  s32 temp_a1;
  *((s32 *) (((s8 *) arg0) + 0x34)) = arg1;
  temp_a1 = *((s32 *) (((s8 *) arg0) + 0x1C));
  temp_a1 = temp_a1 | 2;
  *((s32 *) (((s8 *) arg0) + 0x1C)) = temp_a1;
  new_var = temp_a1 & ((s32) (&D_FFF7FFF7));
  temp_a3 = *((s32 **) (((s8 *) arg0) + 0x8DC));
  *((s32 *) (((s8 *) arg0) + 0x1C)) = (s32) new_var;
  *temp_a3 = (*temp_a3) & (~1);
  if (((arg2 != 0) && ((*((s32 *) (((s8 *) arg0) + 0x3C))) & 0x480)) && (func_088270A0(arg0) <= 0))
  {
    func_088271B0(arg0, 1);
  }
}

}
