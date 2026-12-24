extern "C" {

int Actor_SetHands(int, int, int, int);
int BattleUnit_CheckCond(int *, int);
int BattleUnit_SetHands(int *unit, int arg1, int arg2, int arg3)
{
  int new_var;
  new_var = arg1;
  if (((arg2 | new_var) >= 0) && (BattleUnit_CheckCond(unit, arg3) != 0))
  {
    Actor_SetHands(*unit, arg1, arg2, 0);
  }
  return 0;
}

}
