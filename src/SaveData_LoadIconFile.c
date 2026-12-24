#include "game/funcs.h"
typedef unsigned char undefined;
typedef unsigned char undefined1;
typedef unsigned short undefined2;
typedef unsigned int undefined3;
typedef unsigned int undefined4;
typedef unsigned long long undefined8;
typedef unsigned char byte;
typedef unsigned char uchar;
typedef unsigned short ushort;
typedef unsigned int uint;
typedef unsigned long ulong;
typedef long long longlong;
typedef unsigned long long ulonglong;
typedef unsigned char bool;
typedef int code();
typedef unsigned int size_t;
typedef unsigned short word;
typedef unsigned int dword;
extern char D_08A29B18[1];

void SaveData_LoadIconFile(undefined4 param_1, int param_2, undefined4 param_3)

{
    File_Load(D_08A29B18 + param_2 * 0xff, 0, param_3, 0xffffffff, 0, 0);
    return;
}
