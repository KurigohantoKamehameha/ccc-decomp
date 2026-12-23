#include "game/funcs.h"
typedef unsigned int undefined4;
typedef unsigned int uint;
extern int D_08A2B5F0;
extern int D_08A2B5F4;
extern int D_08A2B5FC;
extern int D_08A2B600;
int memset();
void AssetTable_Create(int param_1)
{
  uint p0;
  if (param_1 > 0)
  {
    p0 = param_1 << 2;
    D_08A2B5F0 = Mem_NewArray(p0);
    if (D_08A2B5F0 != ((undefined4 *) 0x0))
    {
      memset(D_08A2B5F0, 0, p0);
      D_08A2B5FC = param_1;
    }
    D_08A2B5F4 = Mem_NewArray(p0);
    if (D_08A2B5F4 != ((undefined4 *) 0x0))
    {
      memset(D_08A2B5F4, 0, p0);
      D_08A2B600 = param_1;
    }
  }
  return;
}
