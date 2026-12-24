extern "C" {

typedef int s32;
typedef s32 M2C_UNK;
M2C_UNK Actor_ShowWeapon(s32, s32, s32);
s32 BattleUnit_CheckCond(s32 *, M2C_UNK);
s32 BattleUnit_ShowWeapon(s32 *unit, s32 arg1, s32 arg2, M2C_UNK arg3)
{
  s32 new_var;
  new_var = arg1;
  if (((arg2 | new_var) >= 0) && (BattleUnit_CheckCond(unit, arg3) != 0))
  {
    Actor_ShowWeapon(*unit, arg1, arg2);
  }
  return 0;
}

}
