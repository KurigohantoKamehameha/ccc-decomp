extern "C" {

typedef int s32;
typedef signed char s8;
typedef s32 M2C_UNK;
void ServantSkill_List(void *, int);
M2C_UNK memcpy(M2C_UNK *, void *, M2C_UNK);
extern char g_Save;
extern M2C_UNK D_08B28D34;
extern M2C_UNK D_08B28D4C;
extern M2C_UNK D_08B28DB8;
extern M2C_UNK D_08B28DCC;
void Save_SnapshotParams(void)
{
  *((s32 *) (((s8 *) (&g_Save)) + 0xE9C)) = 0;
  memcpy(&D_08B28D34, (&g_Save) + 0xCC4, 0x16);
  memcpy(&D_08B28D4C, (&g_Save) + 0xEB0, 0x6C);
  memcpy(&D_08B28DB8, (&g_Save) + 0xB0, 0x14);
  if (1)
  {
    ServantSkill_List(&D_08B28DCC, 0);
  }
}

}
