extern "C" {

typedef int s32;
typedef signed char s8;
typedef s32 M2C_UNK;
extern M2C_UNK D_08B64FF8;
void ItemMenu_StaticInit(void)
{
  *((s32 *) (((s8 *) (&D_08B64FF8)) + 4)) = (*((s32 *) (((s8 *) (&D_08B64FF8)) + 0)) = 0);
}

}
