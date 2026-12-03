typedef unsigned char undefined;
typedef unsigned char undefined1;
typedef unsigned short undefined2;
typedef unsigned int undefined4;
extern int D_08A29A48;
extern int D_08A2D0A8;
undefined4 *List_Init(undefined4 *param_1, undefined4 param_2);
void func_0890F160(int param_1, int param_2);
void List_PushBack(int param_1, int param_2);
undefined4 *func_0891489C(undefined4 *param_1, undefined1 *param_2, int param_3);
void func_08914C2C(int param_1, char *param_2);
void func_08914C74(int param_1, char *param_2);
void func_08914CBC(int param_1, char *param_2);
void func_08914D04(int param_1, char *param_2);
void func_08914D4C(int param_1, char *param_2);
void func_08914D94(int param_1, volatile unsigned int param_2);
int func_08913ED0(int param_1, undefined4 param_2, undefined4 param_3, undefined4 param_4, undefined4 param_5, undefined4 param_6, undefined4 param_7, undefined4 param_8, undefined2 uStackX_0)
{
  int iVar1;
  List_Init(param_1, 0);
  *((undefined **) (param_1 + 0x44)) = &D_08A2D0A8;
  iVar1 = param_1 + 0x48;
  func_0891489C(iVar1, param_2, param_3);
  List_PushBack(D_08A29A48, param_1);
  func_0890F160(param_1, 7);
  func_08914C2C(iVar1, param_4);
  func_08914C74(iVar1, param_5);
  func_08914CBC(iVar1, param_6);
  func_08914D04(iVar1, param_7);
  func_08914D4C(iVar1, param_8);
  func_08914D94(iVar1, uStackX_0);
  return param_1;
}
