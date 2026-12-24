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
extern int D_08A29AB0;
undefined4 Gfx_DrawPoly(float param_1, float param_2, void *param_3, undefined4 param_4, int param_5,
    undefined4 param_6, int param_7, int param_8);

void SaveDialogTask_Draw(int param_1)

{
    if (*(byte *)(param_1 + 0x690) != '\0') {
        Gfx_DrawPoly(0.0, 0.0, &D_08A29AB0, 0, 0, 0xffffffff, 2, 0);
    }
    return;
}
