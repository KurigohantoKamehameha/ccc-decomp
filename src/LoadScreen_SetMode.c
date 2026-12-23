typedef unsigned int undefined4;
typedef unsigned int uint;
extern int D_08A28C78;
void LoadScreen_SetMode(int param_1)
{
  if (D_08A28C78 != 0)
  {
    if (!(param_1 == 0))
    {
      *((uint *) (D_08A28C78 + 0x4c)) = (*((uint *) (D_08A28C78 + 0x4c))) | 1;
      if (param_1 == 2)
      {
        *((uint *) (D_08A28C78 + 0x4c)) = (*((uint *) (D_08A28C78 + 0x4c))) | 2;
      }
    }
    else
    {
      *((uint *) (D_08A28C78 + 0x4c)) = (*((uint *) (D_08A28C78 + 0x4c))) & 0xfffffffd;
      if (param_1)
      {
      }
      *((uint *) (D_08A28C78 + 0x4c)) = (*((uint *) (D_08A28C78 + 0x4c))) & 0xfffffffe;
    }
    *((undefined4 *) (D_08A28C78 + 0x50)) = 0;
  }
  return;
}
