#include "game/funcs.h"
typedef unsigned int undefined4;
extern int D_08A2B5F0;
extern int D_08A2B5F4;
extern int D_08A2B5FC;
int FieldModel_Delete();
void AssetTable_Clear(void)
{
  int iVar1;
  int iVar2;
  iVar2 = 0;
  if (iVar2 < D_08A2B5FC)
  {
    iVar1 = 0;
    do
    {
      if ((*((void **) (D_08A2B5F4 + iVar1))) != ((void *) 0x0))
      {
        File_Free(*((void **) (D_08A2B5F4 + iVar1)));
        *((undefined4 *) (D_08A2B5F4 + iVar1)) = 0;
      }
      if ((*((int **) (D_08A2B5F0 + iVar1))) != ((int *) 0x0))
      {
        FieldModel_Delete(*((int **) (D_08A2B5F0 + iVar1)));
        *((undefined4 *) (D_08A2B5F0 + iVar1)) = 0;
      }
      iVar2 = iVar2 + 1;
      iVar1 = iVar1 + 4;
    }
    while (iVar2 < D_08A2B5FC);
  }
  return;
}
