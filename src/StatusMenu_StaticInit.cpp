extern "C" {

typedef int s32;
typedef signed char s8;
typedef s32 M2C_UNK;
extern M2C_UNK g_StatusMenuText;
void StatusMenu_StaticInit(void)
{
  *((s32 *) (((s8 *) (&g_StatusMenuText)) + 4)) = (*((s32 *) (((s8 *) (&g_StatusMenuText)) + 0)) = 0);
}

}
