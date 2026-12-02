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
int Actor_FindByName();
int func_088E4210();
int func_088E4284();
int memset();
int strlen();
void func_088D9B44(void *param_1)
{
  size_t sVar1;
  char cStack_111;
  undefined4 uStack_110;
  char acStack_10c[252];
  memset(&uStack_110, 0, 0xff);
  if (sVar1)
  {
  }
  func_088E4210(param_1, &uStack_110);
  func_088E4284(&uStack_110, &uStack_110);
  ;
  acStack_10c[strlen(acStack_10c) - 5] = '\0';
  Actor_FindByName((int) acStack_10c);
  return;
}
