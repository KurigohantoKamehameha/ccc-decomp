extern "C" {

typedef int s32;
int func_088BB430(int);
int func_088BB478(int);
s32 func_088BB7E8(s32 arg0)
{
  char new_var;
  s32 temp_s0;
  temp_s0 = 0xFF;
  temp_s0 = arg0 & temp_s0;
  if (func_088BB430(temp_s0) == 1)
  {
    new_var = 1;
    return new_var;
  }
  return func_088BB478(temp_s0);
}

}
