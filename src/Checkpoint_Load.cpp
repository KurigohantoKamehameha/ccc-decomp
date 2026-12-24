extern "C" {

typedef int s32;
typedef s32 M2C_UNK;
void Save_ApplyLoaded(void);
M2C_UNK memcpy(void *, M2C_UNK *, M2C_UNK *);
extern unsigned char g_Save;
extern M2C_UNK g_Checkpoint;
extern M2C_UNK D_339D8;
void Checkpoint_Load(void)
{
  M2C_UNK *new_var;
  new_var = &g_Checkpoint;
  memcpy((&g_Save) + 0x5C, &g_Checkpoint, &D_339D8);
  Save_ApplyLoaded();
}

}
