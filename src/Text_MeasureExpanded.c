typedef unsigned char undefined; typedef unsigned char undefined1; typedef unsigned short undefined2;
typedef unsigned int undefined3; typedef unsigned int undefined4; typedef unsigned long long undefined8;
typedef unsigned char byte; typedef unsigned char uchar; typedef unsigned short ushort; typedef unsigned int uint;
typedef unsigned long ulong; typedef long long longlong; typedef unsigned long long ulonglong;
typedef unsigned char bool; typedef int code(); typedef unsigned int size_t; typedef unsigned short word; typedef unsigned int dword;
int TextBuf_Reserve();
int Text_Expand();
int Text_Parse();

int Text_MeasureExpanded(byte *param_1,int param_2)

{
  byte *pbVar1;
  int iVar2;
  int local_20;

  if (param_1 == (byte *)0x0) {
    return 0;
  }
  local_20 = Text_Parse((char *)param_1,-1,0xffffffff,-1,-1,(int *)0x0,(int *)0x0,0,(int *)0x0,
                        &local_20,10);
  pbVar1 = TextBuf_Reserve(local_20 + 1);
  pbVar1 = Text_Expand(param_1,pbVar1,local_20 + 1);
  iVar2 = Text_Parse((char *)pbVar1,-1,0xffffffff,-1,param_2,(int *)0x0,(int *)0x0,0,(int *)0x0,
                     (int *)0x0,10);
  return iVar2;
}
