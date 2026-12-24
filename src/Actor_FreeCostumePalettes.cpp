extern "C" {

void CostumePalettes_Dtor(int, int);
void Actor_FreeCostumePalettes(void *arg0, int arg1)
{
  int new_var2;
  int temp_a0;
  int *new_var;
  ;
  if (((*(&arg1)) >= 0) && ((*(&arg1)) < 2))
  {
    new_var2 = (*((int *) (((signed char *) arg0) + 0x9E4))) ^ 0;
    temp_a0 = new_var2;
    if (temp_a0 != 0)
    {
      CostumePalettes_Dtor(temp_a0, 3);
      *((int *) (((signed char *) arg0) + 0x9E4)) = 0;
    }
  }
}

}
