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
extern int g_EffectSavedGuState;
extern int g_EffectSystem;
int EffectContext_ClearCounters();
int EffectRender_BeginStub();
int sceGuGetAllStatus();
int sceGuShadeModel();
int sceGuAlphaFunc();
int sceGuDepthMask();
int sceGuSetStatus();
void sceGuTexOffset(float u, float v);

void EffectRender_Begin(void)

{
    EffectContext_ClearCounters();
    g_EffectSavedGuState = sceGuGetAllStatus();
    sceGuSetStatus(0, 1);
    sceGuAlphaFunc(7, 0, 0xff);
    sceGuSetStatus(1, 1);
    sceGuSetStatus(2, 1);
    sceGuSetStatus(3, 0);
    sceGuSetStatus(4, 1);
    sceGuSetStatus(5, 0);
    sceGuSetStatus(6, 0);
    sceGuSetStatus(7, 0);
    sceGuSetStatus(9, 0);
    sceGuSetStatus(10, 0);
    sceGuSetStatus(0xb, 0);
    sceGuSetStatus(0xc, 0);
    sceGuSetStatus(0xd, 0);
    sceGuSetStatus(0xe, 0);
    sceGuSetStatus(0x15, 0);
    sceGuDepthMask(1);
    sceGuShadeModel(1);
    sceGuTexOffset(0, 0);
    if ((g_EffectSystem & 0x10) != 0) {
        EffectRender_BeginStub();
    }
    return;
}
