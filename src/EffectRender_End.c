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
extern int g_EffectSavedGuState;
extern int g_EffectSystem;
undefined4 *EffectCamera_GetProjection(undefined4 *param_1);
undefined4 *EffectCamera_GetView(undefined4 *param_1);
void sceGuSetAllStatus(uint param_1);
void sceGuSetMatrix(undefined4 param_1, undefined4 param_2);

void EffectRender_End(void)

{
    undefined4 uVar1;
    undefined1 auStack_90[64];
    undefined1 auStack_50[64];

    EffectCamera_GetProjection(auStack_90);
    sceGuSetMatrix(0, auStack_90);
    uVar1 = EffectCamera_GetView(auStack_50);
    sceGuSetMatrix(1, uVar1);
    g_EffectSystem = g_EffectSystem & 0xfffffffd;
    sceGuSetAllStatus(g_EffectSavedGuState);
    return;
}
