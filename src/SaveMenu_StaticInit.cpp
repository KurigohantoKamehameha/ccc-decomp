extern "C" {

typedef int s32;
typedef signed char s8;
typedef s32 M2C_UNK;
extern M2C_UNK g_SaveMenuText;
void SaveMenu_StaticInit(void)
{
  M2C_UNK *new_var;
  new_var = &g_SaveMenuText;
  *((s32 *) (((s8 *) (&g_SaveMenuText)) + 0)) = 0;
  *((s32 *) (((s8 *) new_var) + 4)) = 0;
}

}
