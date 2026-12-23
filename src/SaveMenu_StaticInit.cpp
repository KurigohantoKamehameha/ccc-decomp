extern "C" {

typedef int s32;
typedef signed char s8;
typedef s32 M2C_UNK;
extern M2C_UNK D_08B65530;
void SaveMenu_StaticInit(void)
{
  M2C_UNK *new_var;
  new_var = &D_08B65530;
  *((s32 *) (((s8 *) (&D_08B65530)) + 0)) = 0;
  *((s32 *) (((s8 *) new_var) + 4)) = 0;
}

}
