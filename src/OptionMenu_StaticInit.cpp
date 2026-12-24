extern "C" {

typedef int s32;
typedef signed char s8;
typedef s32 M2C_UNK;
extern M2C_UNK g_OptionMenuText;
void OptionMenu_StaticInit(void)
{
  M2C_UNK *new_var;
  new_var = &g_OptionMenuText;
  *((s32 *) (((s8 *) (&g_OptionMenuText)) + 0)) = 0;
  *((s32 *) (((s8 *) new_var) + 4)) = 0;
}

}
