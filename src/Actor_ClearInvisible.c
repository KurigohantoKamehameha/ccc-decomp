typedef unsigned char undefined; typedef unsigned char undefined1; typedef unsigned short undefined2;
typedef unsigned int undefined3; typedef unsigned int undefined4; typedef unsigned long long undefined8;
typedef unsigned char byte; typedef unsigned char uchar; typedef unsigned short ushort; typedef unsigned int uint;
typedef unsigned long ulong; typedef long long longlong; typedef unsigned long long ulonglong;
typedef unsigned char bool; typedef int code(); typedef unsigned short word; typedef unsigned int dword;
void Actor_StartFade(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4);

void Actor_ClearInvisible(int param_1)

{
  if ((*(uint *)(param_1 + 0x40) & 0x10000) != 0) {
    Actor_StartFade(param_1,0,0xffffffff,0);
    *(undefined1 *)(param_1 + 0x534) = 0xff;
    *(uint *)(param_1 + 0x3f0) = *(uint *)(param_1 + 0x3f0) | 0x40;
    *(uint *)(param_1 + 0x40) = *(uint *)(param_1 + 0x40) & 0xfffeffff;
  }
  return;
}
