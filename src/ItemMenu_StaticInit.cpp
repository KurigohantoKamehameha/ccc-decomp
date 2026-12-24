extern "C" {

typedef int s32;
typedef signed char s8;
typedef s32 M2C_UNK;
extern M2C_UNK g_ItemMenuText;
void ItemMenu_StaticInit(void)
{
  *((s32 *) (((s8 *) (&g_ItemMenuText)) + 4)) = (*((s32 *) (((s8 *) (&g_ItemMenuText)) + 0)) = 0);
}

}
