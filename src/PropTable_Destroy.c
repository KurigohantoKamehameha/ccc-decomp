#include "game/funcs.h"
#include "game/protos.h"
extern int D_08A2B5F8;
extern int D_08A2B604;
int FieldModel_Delete();
void PropTable_Destroy(void)
{
  int iVar1;
  int iVar2;
  if (D_08A2B5F8 != ((void *) 0x0))
  {
    iVar2 = 0;
    if (!D_08A2B604)
    {
    }
    iVar1 = 0;
    if (iVar2 < D_08A2B604)
    {
      do
      {
        FieldModel_Delete(*((int **) (((int) D_08A2B5F8) + iVar1)));
        iVar2 = iVar2 + 1;
        iVar1 = iVar1 + 4;
      }
      while (iVar2 < D_08A2B604);
    }
    Mem_FreeHeap3(D_08A2B5F8);
    D_08A2B5F8 = (void *) 0x0;
    D_08A2B604 = 0;
  }
  return;
}
