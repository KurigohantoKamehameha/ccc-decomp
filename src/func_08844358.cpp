extern "C" {

typedef int s32;
typedef signed char s8;
typedef s32 M2C_UNK;
int func_0883FE08(int);
int func_0883FE44(int);
M2C_UNK func_0884A434(void *, M2C_UNK, s32);
void func_08844358(void *arg0)
{
  long long new_var;
  s32 temp_a0;
  temp_a0 = *((s32 *) (((s8 *) arg0) + 0x50));
  switch (temp_a0)
  {
    case 1:
      if (func_0883FE08(*((s32 *) (((s8 *) arg0) + 0x18))) == 0)
    {
      func_0884A434(arg0, 0, *((s32 *) (((s8 *) arg0) + 0xC4)));
      return;
    }
      new_var = *((s32 *) (((s8 *) arg0) + 0x50));
      return;
      temp_a0 = new_var;

    case 2:
      if (func_0883FE44(*((s32 *) (((s8 *) arg0) + 0x18))) == 0)
    {
      func_0884A434(arg0, 0, *((s32 *) (((s8 *) arg0) + 0xC4)));
    }
      break;

  }

}

}
