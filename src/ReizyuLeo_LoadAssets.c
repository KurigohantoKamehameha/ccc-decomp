typedef unsigned char undefined; typedef unsigned char undefined1; typedef unsigned short undefined2;
typedef unsigned int undefined3; typedef unsigned int undefined4; typedef unsigned long long undefined8;
typedef unsigned char byte; typedef unsigned char uchar; typedef unsigned short ushort; typedef unsigned int uint;
typedef unsigned long ulong; typedef long long longlong; typedef unsigned long long ulonglong;
typedef unsigned char bool; typedef int code(); typedef unsigned int size_t; typedef unsigned short word; typedef unsigned int dword;
extern char D_089B8E40[1];
extern char D_089B8E60[1];
extern char D_089B8E84[1];
extern int D_08A29A48;
extern int D_08A2C9B8;
int Layout_Init();
int func_088B67B0();
int Layout_PlayMotion();
int LayoutRes_Load();
int func_088E5674();
int TexBank_Load();
int List_Init();
int func_0890F160();
int List_PushBack();

int ReizyuLeo_LoadAssets(int param_1)

{
  int iVar1;
  int iVar2;

  List_Init(param_1,0);
  iVar2 = param_1 + 0x50;
  *(undefined **)(param_1 + 0x44) = &D_08A2C9B8;
  Layout_Init(iVar2);
  iVar1 = LayoutRes_Load(D_089B8E40,0x447,1);
  if (((iVar1 != 0) &&
      (iVar1 = func_088E5674(D_089B8E60,0x446), iVar1 != 0)) &&
     (iVar1 = TexBank_Load(D_089B8E84,0x146,0), iVar1 != 0)) {
    func_088B67B0(iVar2,0x447,0x446,0x146,1,1);
    Layout_PlayMotion(iVar2,0,1,0);
    List_PushBack(D_08A29A48,param_1);
    func_0890F160(param_1,7);
  }
  return param_1;
}
