typedef unsigned char undefined; typedef unsigned char undefined1; typedef unsigned short undefined2;
typedef unsigned int undefined3; typedef unsigned int undefined4; typedef unsigned long long undefined8;
typedef unsigned char byte; typedef unsigned char uchar; typedef unsigned short ushort; typedef unsigned int uint;
typedef unsigned long ulong; typedef long long longlong; typedef unsigned long long ulonglong;
typedef unsigned char bool; typedef int code(); typedef unsigned short word; typedef unsigned int dword;
char * func_088E4210(char *param_1,char *param_2);
undefined4 Pak_Request(char *param_1,uint param_2,undefined4 param_3,int param_4,int param_5);
undefined4 * memset(undefined4 *param_1,undefined1 param_2,uint param_3);

void func_088D5CFC(int param_1)

{
  undefined1 auStack_110 [256];

  memset(auStack_110,0,0xff);
  func_088E4210(param_1 + 0x6c,auStack_110);
  Pak_Request(auStack_110,0,0xffffffff,0,0);
  return;
}
