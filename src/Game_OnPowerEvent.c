typedef unsigned char undefined; typedef unsigned char undefined1; typedef unsigned short undefined2;
typedef unsigned int undefined3; typedef unsigned int undefined4; typedef unsigned long long undefined8;
typedef unsigned char byte; typedef unsigned char uchar; typedef unsigned short ushort; typedef unsigned int uint;
typedef unsigned long ulong; typedef long long longlong; typedef unsigned long long ulonglong;
typedef unsigned char bool; typedef int code(); typedef unsigned short word; typedef unsigned int dword;
void Battle_RequestSuspend(void);
void Battle_RequestResume(void);

undefined4 Game_OnPowerEvent(undefined4 param_1,uint param_2)

{
  if ((param_2 & 0x10000) != 0) {
    Battle_RequestSuspend();
  }
  if ((param_2 & 0x40000) != 0) {
    Battle_RequestResume();
  }
  return 0;
}
