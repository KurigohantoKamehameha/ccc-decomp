extern "C" {

typedef int s32;
typedef signed char s8;
void Mob_ClearPartFlags(void *, int);
extern s32 D_08A2933C;
void Layout_ClearFlags(void *arg0, s32 arg1)
{
  long new_var2;
  void *new_var;
  *((s32 *) (((s8 *) arg0) + 4)) = (s32) ((*((s32 *) (((s8 *) arg0) + 4))) & (~arg1));
  new_var2 = D_08A2933C;
  if (arg1 & new_var2)
  {
    Mob_ClearPartFlags(*((void **) (((s8 *) (new_var = *((void **) (((s8 *) arg0) + 0)))) + 4)), 0x200);
  }
}

}
