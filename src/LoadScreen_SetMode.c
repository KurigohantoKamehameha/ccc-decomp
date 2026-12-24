typedef unsigned int undefined4;
typedef unsigned int uint;
extern int g_LoadScreen;
void LoadScreen_SetMode(int param_1)
{
  if (g_LoadScreen != 0)
  {
    if (!(param_1 == 0))
    {
      *((uint *) (g_LoadScreen + 0x4c)) = (*((uint *) (g_LoadScreen + 0x4c))) | 1;
      if (param_1 == 2)
      {
        *((uint *) (g_LoadScreen + 0x4c)) = (*((uint *) (g_LoadScreen + 0x4c))) | 2;
      }
    }
    else
    {
      *((uint *) (g_LoadScreen + 0x4c)) = (*((uint *) (g_LoadScreen + 0x4c))) & 0xfffffffd;
      if (param_1)
      {
      }
      *((uint *) (g_LoadScreen + 0x4c)) = (*((uint *) (g_LoadScreen + 0x4c))) & 0xfffffffe;
    }
    *((undefined4 *) (g_LoadScreen + 0x50)) = 0;
  }
  return;
}
