typedef unsigned char undefined; typedef unsigned char undefined1; typedef unsigned short undefined2;
typedef unsigned int undefined3; typedef unsigned int undefined4; typedef unsigned long long undefined8;
typedef unsigned char byte; typedef unsigned char uchar; typedef unsigned short ushort; typedef unsigned int uint;
typedef unsigned long ulong; typedef long long longlong; typedef unsigned long long ulonglong;
typedef unsigned char bool; typedef int code(); typedef unsigned short word; typedef unsigned int dword;

undefined4 InfoMatPop_IndexToId(undefined4 param_1)

{
  switch(param_1) {
  case 0:
    return 0x24;
  case 1:
    return 0x22;
  case 2:
    return 0x29;
  case 3:
    return 0x25;
  case 4:
    return 0x23;
  case 5:
    return 0x27;
  case 6:
    return 0xe;
  case 7:
    return 0x14;
  default:
    return 0xffffffff;
  }
}
