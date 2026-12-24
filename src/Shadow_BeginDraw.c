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
extern int g_ShadowSavedState;
void sceGuDisable(uint param_1);
undefined4 sceGuGetAllStatus(void);
void sceGuShadeModel(undefined4 param_1);
void sceGuTexMode(undefined4 param_1, undefined4 param_2, undefined4 param_3, undefined4 param_4);
void sceGuAmbient(uint param_1);
void sceGuBlendFunc(int param_1, uint param_2, int param_3, uint param_4, uint param_5);
void sceGuDepthMask(uint param_1);
void sceGuEnable(uint param_1);
void sceGuTexFilter(uint param_1, int param_2);
void sceGuTexFunc(uint param_1, int param_2);
void sceGuTexMapMode(uint param_1, uint param_2, int param_3);
void sceGuTexProjMapMode(uint param_1);
void sceGuTexWrap(uint param_1, int param_2);

void Shadow_BeginDraw(void)

{
    g_ShadowSavedState = sceGuGetAllStatus();
    sceGuEnable(1);
    sceGuTexFilter(1, 1);
    sceGuShadeModel(0);
    sceGuTexWrap(1, 1);
    sceGuEnable(0);
    sceGuEnable(4);
    sceGuDisable(5);
    sceGuDisable(6);
    sceGuDisable(7);
    sceGuDepthMask(1);
    sceGuBlendFunc(2, 2, 10, 0, 0xffffffff);
    sceGuTexFunc(0, 0);
    sceGuTexMode(1, 0, 0, 0);
    sceGuTexMapMode(1, 0, 0);
    sceGuTexProjMapMode(0);
    sceGuAmbient(0xff9b9b9b);
    return;
}
