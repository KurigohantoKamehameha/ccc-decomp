extern "C" {

typedef int s32;
typedef short s16;
typedef signed char s8;
typedef s32 M2C_UNK;
void Var_Set(int, int);
int func_08806764(int);
void Config_SetDefaults(void);
M2C_UNK memset(M2C_UNK *, M2C_UNK, M2C_UNK *);
extern M2C_UNK g_Save;
extern M2C_UNK D_67410;
void func_0880701C(void)
{
  s32 new_var;
  memset(&g_Save, 0, &D_67410);
  Config_SetDefaults();
  *((s32 *) (((s8 *) (&g_Save)) + 0x7C)) = 1;
  *((s32 *) (((s8 *) (&g_Save)) + 0x6C)) = -1;
  *((s32 *) (((s8 *) (&g_Save)) + 8)) = -1;
  *((s32 *) (((s8 *) (&g_Save)) + 0x24)) = -1;
  *((s32 *) (((s8 *) (&g_Save)) + 0x10)) = 1;
  *((s32 *) (((s8 *) (&g_Save)) + 0x14)) = 1;
  *((s32 *) (((s8 *) (&g_Save)) + 0x18)) = 1;
  *((s16 *) (((s8 *) (&g_Save)) + 0x1C)) = 0;
  *((s16 *) (((s8 *) (&g_Save)) + 0x1E)) = 0;
  *((s16 *) (((s8 *) (&g_Save)) + 0x20)) = 0;
  *((s16 *) (((s8 *) (&g_Save)) + 0x22)) = 0;
  new_var = 1;
  *((s32 *) (((s8 *) (&g_Save)) + 0xCDC)) = 0;
  *((s32 *) (((s8 *) (&g_Save)) + 0xCE0)) = func_08806764(1);
  *((s32 *) (((s8 *) (&g_Save)) + 8)) = new_var;
  *((s32 *) (((s8 *) (&g_Save)) + 0xC)) = new_var;
  *((s32 *) (((s8 *) (&g_Save)) + 0x24)) = 0x11;
  *((s32 *) (((s8 *) (&g_Save)) + 0x28)) = new_var;
  *((s32 *) (((s8 *) (&g_Save)) + 0x38)) = 0x11;
  *((s32 *) (((s8 *) (&g_Save)) + 0x3C)) = new_var;
  Var_Set(0x12, new_var);
  Var_Set(0x13, *((s32 *) (((s8 *) (&g_Save)) + 0x28)));
  Var_Set(0x15, new_var = *((s32 *) (((s8 *) (&g_Save)) + 0x24)));
}

}
