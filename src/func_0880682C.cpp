extern "C" {

typedef int s32;
typedef signed char s8;
typedef s32 M2C_UNK;
int func_08805944(void);
void func_08806790(void);
void Field_RequestArea(int, int);
extern M2C_UNK g_GameState;
void func_0880682C(void)
{
  if (func_08805944() == 0)
  {
    func_08806790();
 do { } while (0);
    return;
  }
  if (func_08805944() == 8)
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
