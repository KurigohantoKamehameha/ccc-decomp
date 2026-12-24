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
extern int g_EffectWorkBuffer;
void sceGuTexMode(undefined4 param_1, undefined4 param_2, undefined4 param_3, undefined4 param_4);
void sceGuTexImage(int param_1, undefined4 param_2, undefined4 param_3, uint param_4, uint param_5);
void sceGuScissor(undefined4 param_1, undefined4 param_2, undefined4 param_3, undefined4 param_4);
void sceGuTexFilter(uint param_1, int param_2);
void sceGuTexFunc(uint param_1, int param_2);

void EffectScreen_SetWorkTexture(undefined4 param_1, undefined4 param_2)

{
    if (g_EffectWorkBuffer != 0) {
        sceGuTexFunc(0, 0);
        sceGuTexFilter(1, 1);
        sceGuTexMode(1, 0, 0, 0);
        sceGuTexImage(0, param_1, param_2, param_1, g_EffectWorkBuffer);
        sceGuScissor(0, 0, 0x1e0, 0x110);
    }
    return;
}
