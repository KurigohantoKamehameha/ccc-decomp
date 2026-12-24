extern "C" {

typedef int s32;
typedef s32 M2C_UNK;
M2C_UNK Save_SetResumePoint(M2C_UNK, M2C_UNK, M2C_UNK);
M2C_UNK memcpy(M2C_UNK *, void *, M2C_UNK *);
extern unsigned char g_Save;
extern M2C_UNK g_Checkpoint;
extern M2C_UNK D_339D8;
void Checkpoint_Create(void)
{
  M2C_UNK *new_var;
  Save_SetResumePoint(0, -1, -1);
  new_var = &g_Checkpoint;
  memcpy(new_var, (&g_Save) + 0x5C, &D_339D8);
}

}
