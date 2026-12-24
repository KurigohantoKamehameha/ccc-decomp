extern "C" {

typedef int s32;
typedef s32 M2C_UNK;
M2C_UNK memcpy(M2C_UNK *, void *, M2C_UNK *);
extern char g_Save;
extern M2C_UNK g_Checkpoint;
extern M2C_UNK D_339D8;
void Checkpoint_Store(void)
{
  memcpy(&g_Checkpoint, (&g_Save) + 0x5C, &D_339D8);
}

}
