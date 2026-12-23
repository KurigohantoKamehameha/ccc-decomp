typedef unsigned char undefined; typedef unsigned char undefined1; typedef unsigned short undefined2;
typedef unsigned int undefined3; typedef unsigned int undefined4; typedef unsigned long long undefined8;
typedef unsigned char byte; typedef unsigned char uchar; typedef unsigned short ushort; typedef unsigned int uint;
typedef unsigned long ulong; typedef long long longlong; typedef unsigned long long ulonglong;
typedef unsigned char bool; typedef int code(); typedef unsigned short word; typedef unsigned int dword;

undefined4 Effect_NeedsUnitMatrix(int param_1,int param_2)

{
  if ((param_1 == 0x31f9000) && (param_2 == 0x17)) {
    return 1;
  }
  if ((param_1 == 0x325d000) && (param_2 == 0x17)) {
    return 1;
  }
  return 0;
}
