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
extern int D_089B4CC8;
extern int D_08A29A48;
extern int D_08A2C5E8;
int func_088B9400();
int List_Init();
int func_0890F160();
int List_PushBack();
int func_089A0304();
int func_089A045C();
undefined4 *func_0887344C(undefined4 *param_1, undefined4 param_2, undefined4 param_3)
{
  undefined4 *new_var3;
  undefined4 new_var2;
  int new_var;
  List_Init(param_1, 0);
  new_var2 = param_2;
  param_1[0x11] = &D_08A2C5E8;
  new_var3 = param_1;
  new_var3 = new_var3 + 0x14;
  func_088B9400(new_var3);
  func_089A0304(param_1 + 0x28);
  param_1[0x2e] = 0;
  param_1[0x2f] = new_var2;
  param_1[0x30] = param_3;
  new_var = D_08A29A48;
  List_PushBack(new_var, (int) param_1);
  func_0890F160((int) param_1, 7);
  func_089A045C(param_1 + 0x28, (undefined4 *) (&D_089B4CC8), '\0');
  if (((int) param_1[0x2f]) <= (1 - 1))
  {
    param_1[0x2f] = 1;
  }
  return param_1;
}
