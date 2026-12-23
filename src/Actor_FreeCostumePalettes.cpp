extern "C" {

typedef int s32;
typedef signed char s8;
void CostumePalettes_Dtor(int, int);
void Actor_FreeCostumePalettes(void *arg0, s32 arg1)
{
  int new_var2;
  s32 temp_a0;
  s32 *new_var;
  ;
  if (((*(&arg1)) >= 0) && ((*(&arg1)) < 2))
  {
    new_var2 = (*((s32 *) (((s8 *) arg0) + 0x9E4))) ^ 0;
    temp_a0 = new_var2;
    if (temp_a0 != 0)
    {
      CostumePalettes_Dtor(temp_a0, 3);
      *((s32 *) (((s8 *) arg0) + 0x9E4)) = 0;
    }
  }
}

}
