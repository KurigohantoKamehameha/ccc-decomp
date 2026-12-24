extern "C" {

typedef int s32;
typedef signed char s8;
typedef s32 M2C_UNK;
void ServantSkill_List(void *, int);
M2C_UNK memcpy(M2C_UNK *, void *, M2C_UNK);
extern char g_Save;
extern M2C_UNK g_SnapshotMasterParams;
extern M2C_UNK g_SnapshotServantParam;
extern M2C_UNK g_SnapshotAbilities;
extern M2C_UNK g_SnapshotSkills;
void Save_SnapshotParams(void)
{
  *((s32 *) (((s8 *) (&g_Save)) + 0xE9C)) = 0;
  memcpy(&g_SnapshotMasterParams, (&g_Save) + 0xCC4, 0x16);
  memcpy(&g_SnapshotServantParam, (&g_Save) + 0xEB0, 0x6C);
  memcpy(&g_SnapshotAbilities, (&g_Save) + 0xB0, 0x14);
  if (1)
  {
    ServantSkill_List(&g_SnapshotSkills, 0);
  }
}

}
