typedef unsigned char undefined; typedef unsigned char undefined1; typedef unsigned short undefined2;
typedef unsigned int undefined3; typedef unsigned int undefined4; typedef unsigned long long undefined8;
typedef unsigned char byte; typedef unsigned char uchar; typedef unsigned short ushort; typedef unsigned int uint;
typedef unsigned long ulong; typedef long long longlong; typedef unsigned long long ulonglong;
typedef unsigned char bool; typedef int code(); typedef unsigned int size_t; typedef unsigned short word; typedef unsigned int dword;
extern char D_089BC508[1];
extern char D_089BC530[1];
extern char D_089BC554[1];
extern int g_DayResult;
int func_08805944();
int func_08893FE4();
int func_088A2A78();
int func_088BA304();
int DayResult_Ctor();
int func_088C939C();
int Mem_New();
int LayoutRes_Load();
int LayoutRes_Get();
int func_088E4AE0();
int func_088E4C00();
void func_088E4E24(int param_1, float * param_2);
int func_088E5674();
int TexBank_Load();
int func_0890F1EC();

void DayResult_LoadAssets(void)

{
  int iVar1;
  void *pvVar2;
  void *p0;
  float local_20 [4];

  local_20[0] = 240.0;
  local_20[1] = 136.0;
  local_20[2] = 0.0;
  TexBank_Load(D_089BC508,0x11b,0);
  LayoutRes_Load(D_089BC530,0x36,(void *)0x1);
  func_088E5674(D_089BC554,0x17);
  iVar1 = LayoutRes_Get(0x36,1);
  func_088E4E24(iVar1,local_20);
  pvVar2 = (void *)LayoutRes_Get(0x36,1);
  func_088E4AE0(pvVar2,0x11b);
  pvVar2 = (void *)LayoutRes_Get(0x36,1);
  func_088E4C00(pvVar2,0);
  pvVar2 = (void *)LayoutRes_Get(0x36,1);
  func_088BA304(pvVar2,1);
  pvVar2 = (void *)0x0;
  p0 = Mem_New(0xd0);
  if (p0 != (void *)0x0) {
    DayResult_Ctor(p0);
    pvVar2 = p0;
  }
  g_DayResult = pvVar2;
  func_088C939C((int)pvVar2);
  func_0890F1EC(g_DayResult,'\0');
  iVar1 = func_08805944();
  if (iVar1 != -1) {
    func_08893FE4(0);
    func_088A2A78();
  }
  return;
}
