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
extern char D_08A1FFE4[1];
int Model_SetUvAnim();
int UvAnimData_Release();
int UvAnimData_LoadFileMode4();
int sprintf();
int memset();

void BgField_ChangeModelTexAnim(undefined4 *param_1, int param_2, undefined4 param_3)

{
    uint *puVar1;
    uint *puVar2;
    undefined1 auStack_110[256];

    puVar2 = (uint *)(param_1[2] + param_2 * 0x6c0);
    if ((puVar2 != (uint *)0x0) && ((*puVar2 & 1) != 0)) {
        memset(auStack_110, 0, 0xff);
        sprintf(auStack_110, D_08A1FFE4, *param_1, param_3);
        puVar1 = puVar2 + 0x90;
        UvAnimData_Release(puVar1);
        UvAnimData_LoadFileMode4(puVar1, auStack_110);
        Model_SetUvAnim(puVar2 + 4, puVar1);
    }
    return;
}
