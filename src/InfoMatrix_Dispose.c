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

void InfoMatrix_Dispose(InfoMatrix *matrix,uint param_2)
{
  if (matrix != 0) {
    matrix->vtable = &InfoMatrix_vtable;
    ScrollBar_Dtor( (char *)&matrix->scrollBar,2);
    __vec_delete( (char *)matrix->groups,8,0x810,InfoMatrixGroups_Dtor,0,0);
    InfoMatrixGroups_Dtor( (char *)&matrix->current,2);
    InfoMatrixRules_Dtor( (char *)matrix->rules,2);
    FileBuf_Dtor( (char *)&matrix->text,2);
    Layout_Dtor((Layout *)((char *)&matrix->indicator12A0),2);
    Layout_Dtor((Layout *)((char *)&matrix->indicator1240),2);
    InfoMatrixState_Dtor( (char *)&matrix->state,2);
    __vec_delete( (char *)matrix->surfaces1120,3,0x50,Surface_Dtor,0,0);
    Surface_Dtor( (char *)&matrix->matrixIcon,2);
    __vec_delete( (char *)matrix->surfacesFE0,3,0x50,Surface_Dtor,0,0);
    __vec_delete( (char *)matrix->surfacesEF0,3,0x50,Surface_Dtor,0,0);
    __vec_delete( (char *)matrix->surfacesAE0,0xd,0x50,Surface_Dtor,0,0);
    __vec_delete( (char *)matrix->surfaces860,8,0x50,Surface_Dtor,0,0);
    __vec_delete( (char *)matrix->icons,5,0x50,Surface_Dtor,0,0);
    __vec_delete( (char *)matrix->numbers,8,0x50,Surface_Dtor,0,0);
    __vec_delete( (char *)matrix->charaIcons,8,0x50,Surface_Dtor,0,0);
    Layout_Delete((Layout *)((char *)&matrix->layout170),2);
    Layout_Delete((Layout *)((char *)&matrix->mainLayout),2);
    Layout_Delete((Layout *)((char *)&matrix->tabLayout),2);
    Layout_Delete((Layout *)((char *)&matrix->layout),2);
    List_Release(matrix,0);
    if ((param_2 & 1) != 0) {
      Mem_Free(matrix);
    }
  }
  return;
}
