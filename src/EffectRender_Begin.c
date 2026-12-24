typedef unsigned char undefined; typedef unsigned char undefined1; typedef unsigned short undefined2;
typedef unsigned int undefined3; typedef unsigned int undefined4; typedef unsigned long long undefined8;
typedef unsigned char byte; typedef unsigned char uchar; typedef unsigned short ushort; typedef unsigned int uint;
typedef unsigned long ulong; typedef long long longlong; typedef unsigned long long ulonglong;
typedef unsigned char bool; typedef int code(); typedef unsigned int size_t; typedef unsigned short word; typedef unsigned int dword;
extern int g_EffectSavedGuState;
extern int g_EffectSystem;
int EffectContext_ClearCounters();
int EffectRender_BeginStub();
int func_08996A84();
int func_08997078();
int sceGuAlphaFunc();
int sceGuDepthMask();
int sceGuDisable();
void sceGuTexOffset(float u, float v);

void EffectRender_Begin(void)

{
  EffectContext_ClearCounters();
  g_EffectSavedGuState = func_08996A84();
  sceGuDisable(0,1);
  sceGuAlphaFunc(7,0,0xff);
  sceGuDisable(1,1);
  sceGuDisable(2,1);
  sceGuDisable(3,0);
  sceGuDisable(4,1);
  sceGuDisable(5,0);
  sceGuDisable(6,0);
  sceGuDisable(7,0);
  sceGuDisable(9,0);
  sceGuDisable(10,0);
  sceGuDisable(0xb,0);
  sceGuDisable(0xc,0);
  sceGuDisable(0xd,0);
  sceGuDisable(0xe,0);
  sceGuDisable(0x15,0);
  sceGuDepthMask(1);
  func_08997078(1);
  sceGuTexOffset(0,0);
  if ((g_EffectSystem & 0x10) != 0) {
    EffectRender_BeginStub();
  }
  return;
}
