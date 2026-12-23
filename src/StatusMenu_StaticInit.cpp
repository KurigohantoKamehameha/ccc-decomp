extern "C" {

typedef int s32;
typedef signed char s8;
typedef s32 M2C_UNK;
extern M2C_UNK D_08B655B8;
void StatusMenu_StaticInit(void)
{
  *((s32 *) (((s8 *) (&D_08B655B8)) + 4)) = (*((s32 *) (((s8 *) (&D_08B655B8)) + 0)) = 0);
}

}
