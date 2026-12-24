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
int ScreenFx_DrawToBuffer();
int ScreenFx_BlurInto();
int ScreenFx_Smooth();
int sceGuColor();
int sceGuBlendFunc();
int sceGuSetStatus();

void ScreenFx_DrawBloom(int param_1, uint param_2, undefined4 param_3, int param_4)

{
    sceGuSetStatus(9, 1);
    sceGuColor(param_2 << 0x10 | param_2 << 8 | param_2);
    ScreenFx_DrawToBuffer(*(undefined4 *)(param_1 + 8), 0x100, *(undefined4 *)(param_1 + 4), 0x200, 0, 0);
    sceGuColor(0xffffffff);
    ScreenFx_DrawToBuffer(*(undefined4 *)(param_1 + 0xc), 0x80, *(undefined4 *)(param_1 + 8), 0x100, 0, 0);
    sceGuSetStatus(4, 1);
    sceGuBlendFunc(0, 0, 10, 0, 0);
    ScreenFx_Smooth(*(undefined4 *)(param_1 + 0xc), 0x80, param_3);
    sceGuSetStatus(4, 0);
    sceGuColor(param_4 << 0x18 | 0xffffff);
    ScreenFx_DrawToBuffer(*(undefined4 *)(param_1 + 0x10), 0x80, *(undefined4 *)(param_1 + 0xc), 0x80, 0, 0);
    sceGuSetStatus(4, 1);
    sceGuSetStatus(2, 1);
    sceGuBlendFunc(0, 2, 10, 0, 0xffffffff);
    ScreenFx_BlurInto(*(undefined4 *)(param_1 + 0x10), 0x80, *(undefined4 *)(param_1 + 0xc), 0x80, 1, 2);
    sceGuSetStatus(2, 0);
    sceGuBlendFunc(0, 2, 10, 0, 0xffffffff);
    sceGuColor(0xffffffff);
    ScreenFx_DrawToBuffer(*(undefined4 *)(param_1 + 4), 0x200, *(undefined4 *)(param_1 + 0x10), 0x80, 0, 0);
    sceGuSetStatus(4, 0);
    sceGuSetStatus(9, 0);
    return;
}
