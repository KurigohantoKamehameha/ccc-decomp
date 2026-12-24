#include "game/funcs.h"
#include "game/protos.h"
#include "game/layout.h"
#include "game/info_matrix.h"
typedef unsigned char undefined; typedef unsigned char undefined1; typedef unsigned short undefined2;
typedef unsigned int undefined3; typedef unsigned int undefined4; typedef unsigned long long undefined8;
typedef unsigned char byte; typedef unsigned char uchar; typedef unsigned short ushort; typedef unsigned int uint;
typedef unsigned long ulong; typedef long long longlong; typedef unsigned long long ulonglong;
typedef unsigned char bool; typedef int code(); typedef unsigned int size_t; typedef unsigned short word; typedef unsigned int dword;
extern int InfoMatrix_vtable;
int InfoMatrixRules_Dtor();
int InfoMatrixGroups_Dtor();
int ScrollBar_Dtor();
int __vec_delete();
int InfoMatrixState_Dtor();

void InfoMatrix_Dispose(InfoMatrix *param_1,uint param_2)

{
  if (param_1 != 0) {
    param_1->vtable = &InfoMatrix_vtable;
    ScrollBar_Dtor( (char *)&param_1->scrollBar,2);
    __vec_delete( (char *)param_1->groups,8,0x810,InfoMatrixGroups_Dtor,0,0);
    InfoMatrixGroups_Dtor( (char *)&param_1->current,2);
    InfoMatrixRules_Dtor( (char *)param_1->rules,2);
    FileBuf_Dtor( (char *)&param_1->text,2);
    Layout_Dtor((Layout *)((char *)&param_1->indicator12A0),2);
    Layout_Dtor((Layout *)((char *)&param_1->indicator1240),2);
    InfoMatrixState_Dtor( (char *)&param_1->state,2);
    __vec_delete( (char *)param_1->surfaces1120,3,0x50,Surface_Dtor,0,0);
    Surface_Dtor( (char *)&param_1->matrixIcon,2);
    __vec_delete( (char *)param_1->surfacesFE0,3,0x50,Surface_Dtor,0,0);
    __vec_delete( (char *)param_1->surfacesEF0,3,0x50,Surface_Dtor,0,0);
    __vec_delete( (char *)param_1->surfacesAE0,0xd,0x50,Surface_Dtor,0,0);
    __vec_delete( (char *)param_1->surfaces860,8,0x50,Surface_Dtor,0,0);
    __vec_delete( (char *)param_1->icons,5,0x50,Surface_Dtor,0,0);
    __vec_delete( (char *)param_1->numbers,8,0x50,Surface_Dtor,0,0);
    __vec_delete( (char *)param_1->charaIcons,8,0x50,Surface_Dtor,0,0);
    Layout_Delete((Layout *)((char *)&param_1->layout170),2);
    Layout_Delete((Layout *)((char *)&param_1->mainLayout),2);
    Layout_Delete((Layout *)((char *)&param_1->tabLayout),2);
    Layout_Delete((Layout *)((char *)&param_1->layout),2);
    List_Release(param_1,0);
    if ((param_2 & 1) != 0) {
      Mem_Free(param_1);
    }
  }
  return;
}
