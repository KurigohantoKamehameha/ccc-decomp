extern "C" {

typedef int s32;
typedef signed char s8;
typedef s32 M2C_UNK;
int Day_GetRound(void);
void Day_Advance(void);
void Field_RequestArea(int, int);
extern M2C_UNK g_GameState;
void Day_RequestNext(void)
{
  if (Day_GetRound() == 0)
  {
    Day_Advance();
 do { } while (0);
    return;
  }
  if (Day_GetRound() == 8)
  {
    Field_RequestArea(2, 0);
 do { } while (0);
    return;
  }
  *((s32 *) (((s8 *) (&g_GameState)) + 0xC)) = 6;
  *((s32 *) (((s8 *) (&g_GameState)) + 4)) = (s32) ((*((s32 *) (((s8 *) (&g_GameState)) + 4))) | 0x400);
  Field_RequestArea(0x16, 0);
}

}
