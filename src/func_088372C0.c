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
typedef unsigned short word;
typedef unsigned int dword;
undefined4 func_088372C0(undefined4 param_1, undefined4 *param_2)
{
  int new_var;
  new_var = 0;
  switch (param_1)
  {
    case 9:
      return *param_2;

    case 10:
      return param_2[1];

    case 0xb:
      return param_2[2];

    case 0xc:
      return param_2[3];

    case 0xd:
      return param_2[4];

    case 0xe:
      return param_2[5];

    case 0xf:
      return param_2[6];

    case 0x10:
      return param_2[7];

    case 0x11:
      return param_2[8];

    default:
      return new_var;

  }

}
