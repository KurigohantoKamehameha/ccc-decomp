typedef unsigned char undefined; typedef unsigned char undefined1; typedef unsigned short undefined2;
typedef unsigned int undefined3; typedef unsigned int undefined4; typedef unsigned long long undefined8;
typedef unsigned char byte; typedef unsigned char uchar; typedef unsigned short ushort; typedef unsigned int uint;
typedef unsigned long ulong; typedef long long longlong; typedef unsigned long long ulonglong;
typedef unsigned char bool; typedef int code(); typedef unsigned int size_t; typedef unsigned short word; typedef unsigned int dword;
extern char D_089BCCB8[1];
extern char D_089BCCD8[1];
extern char D_089BCCF8[1];
int LayoutRes_Load();
int LayoutRes_Get();
int func_088E4AE0();
int func_088E4C00();
void func_088E4E24(int param_1, float * param_2);
int func_088E5674();
int TexBank_Load();

void MoveSelect_LoadAssets(void)

{
  int iVar1;
  void *pvVar2;
  float local_20 [4];

  local_20[0] = 240.0;
  local_20[1] = 136.0;
  local_20[2] = 0.0;
  LayoutRes_Load(D_089BCCB8,0x41,(void *)0x1);
  TexBank_Load(D_089BCCD8,0x112,0);
  func_088E5674(D_089BCCF8,0x18);
  iVar1 = LayoutRes_Get(0x41,1);
  func_088E4E24(iVar1,local_20);
  pvVar2 = (void *)LayoutRes_Get(0x41,1);
  func_088E4AE0(pvVar2,0x112);
  pvVar2 = (void *)LayoutRes_Get(0x41,1);
  func_088E4C00(pvVar2,0xc);
  return;
}
