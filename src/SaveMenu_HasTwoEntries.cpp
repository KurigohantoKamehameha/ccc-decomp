extern "C" {

typedef int s32;
typedef signed char s8;
s32 SaveMenu_HasTwoEntries(void *arg0)
{
  s32 temp_a0;
  temp_a0 = *((s32 *) (((s8 *) arg0) + 0x2A0));
  if ((((temp_a0 == 1) || (temp_a0 == 2)) || (temp_a0 == 3)) || (temp_a0 == 5))
  {
    temp_a0 = 1;
    return temp_a0;
  }
  return 0;
}

}
