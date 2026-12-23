extern "C" {

typedef int s32;
typedef signed char s8;
void BattleUnit_SetTurnTarget(void *arg0, s32 arg1, s32 arg2)
{
  int new_var;
  new_var = (arg2 & 0xFF) != 0;
  *((s32 *) (((s8 *) arg0) + 0xC8)) = arg1;
  *((s32 *) (((s8 *) arg0) + 0xCC)) = (s32) new_var;
}

}
