#include "game/funcs.h"
#include "game/protos.h"
#include "game/layout.h"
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

void InfoMatrix_Dispose(int param_1,uint param_2)

{
  if (param_1 != 0) {
    *(undefined **)(param_1 + 0x44) = &InfoMatrix_vtable;
    ScrollBar_Dtor(param_1 + 0x61c0,2);
    __vec_delete(param_1 + 0x213c,8,0x810,InfoMatrixGroups_Dtor,0,0);
    InfoMatrixGroups_Dtor(param_1 + 0x192c,2);
    InfoMatrixRules_Dtor(param_1 + 0x1320,2);
    FileBuf_Dtor(param_1 + 0x1314,2);
    Layout_Dtor((Layout *)(param_1 + 0x12a0),2);
    Layout_Dtor((Layout *)(param_1 + 0x1240),2);
    InfoMatrixState_Dtor(param_1 + 0x1210,2);
    __vec_delete(param_1 + 0x1120,3,0x50,Surface_Dtor,0,0);
    Surface_Dtor(param_1 + 0x10d0,2);
    __vec_delete(param_1 + 0xfe0,3,0x50,Surface_Dtor,0,0);
    __vec_delete(param_1 + 0xef0,3,0x50,Surface_Dtor,0,0);
    __vec_delete(param_1 + 0xae0,0xd,0x50,Surface_Dtor,0,0);
    __vec_delete(param_1 + 0x860,8,0x50,Surface_Dtor,0,0);
    __vec_delete(param_1 + 0x6d0,5,0x50,Surface_Dtor,0,0);
    __vec_delete(param_1 + 0x450,8,0x50,Surface_Dtor,0,0);
    __vec_delete(param_1 + 0x1d0,8,0x50,Surface_Dtor,0,0);
    Layout_Delete((Layout *)(param_1 + 0x170),2);
    Layout_Delete((Layout *)(param_1 + 0x110),2);
    Layout_Delete((Layout *)(param_1 + 0xb0),2);
    Layout_Delete((Layout *)(param_1 + 0x50),2);
    List_Release(param_1,0);
    if ((param_2 & 1) != 0) {
      Mem_Free(param_1);
    }
  }
  return;
}
