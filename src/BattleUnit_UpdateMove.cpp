extern "C" {

typedef int s32;
typedef signed char s8;
typedef s32 M2C_UNK;
int CharaId_HasAdvanceCam(int);
int CharaId_HasReturnCam(int);
M2C_UNK BattleUnit_StepMove(void *, M2C_UNK, s32);
void BattleUnit_UpdateMove(void *arg0)
{
  long long new_var;
  s32 temp_a0;
  temp_a0 = *((s32 *) (((s8 *) arg0) + 0x50));
  switch (temp_a0)
  {
    case 1:
      if (CharaId_HasAdvanceCam(*((s32 *) (((s8 *) arg0) + 0x18))) == 0)
    {
      BattleUnit_StepMove(arg0, 0, *((s32 *) (((s8 *) arg0) + 0xC4)));
      return;
    }
      new_var = *((s32 *) (((s8 *) arg0) + 0x50));
      return;
      temp_a0 = new_var;

    case 2:
      if (CharaId_HasReturnCam(*((s32 *) (((s8 *) arg0) + 0x18))) == 0)
    {
      BattleUnit_StepMove(arg0, 0, *((s32 *) (((s8 *) arg0) + 0xC4)));
    }
      break;

  }

}

}
