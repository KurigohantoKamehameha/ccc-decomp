typedef unsigned char undefined; typedef unsigned char undefined1; typedef unsigned short undefined2;
typedef unsigned int undefined3; typedef unsigned int undefined4; typedef unsigned long long undefined8;
typedef unsigned char byte; typedef unsigned char uchar; typedef unsigned short ushort; typedef unsigned int uint;
typedef unsigned long ulong; typedef long long longlong; typedef unsigned long long ulonglong;
typedef unsigned char bool; typedef int code(); typedef unsigned int size_t; typedef unsigned short word; typedef unsigned int dword;
#define false 0
extern char D_089BB8B4[1];
int strstr();

bool Text_HasRuby(char *param_1)

{
  char *pcVar1;

  if (param_1 == (char *)0x0) {
    return false;
  }
  pcVar1 = strstr(param_1,D_089BB8B4);
  return pcVar1 != (char *)0x0;
}
