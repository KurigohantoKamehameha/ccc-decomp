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
typedef unsigned short word;
typedef unsigned int dword;
void SaveData_FormatDetail(undefined4 param_1, undefined4 param_2, undefined4 *param_3);
void SaveData_FormatTitle(undefined4 param_1, undefined4 param_2, int param_3);

void SaveData_FormatSfo(int *param_1, int param_2)

{
    int iVar1;
    undefined1 auStack_10[4];

    iVar1 = *param_1;
    SaveData_FormatTitle(auStack_10, param_2 + 0x100, iVar1 + 8);
    SaveData_FormatDetail(auStack_10, param_2 + 0x180, iVar1 + 8);
    return;
}
