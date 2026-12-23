typedef unsigned char undefined; typedef unsigned char undefined1; typedef unsigned short undefined2;
typedef unsigned int undefined3; typedef unsigned int undefined4; typedef unsigned long long undefined8;
typedef unsigned char byte; typedef unsigned char uchar; typedef unsigned short ushort; typedef unsigned int uint;
typedef unsigned long ulong; typedef long long longlong; typedef unsigned long long ulonglong;
typedef unsigned char bool; typedef int code(); typedef unsigned short word; typedef unsigned int dword;
void Actor_SpawnReappearEffect(int param_1);
void Actor_StartFade(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4);

void Actor_Reappear(int param_1)

{
  *(undefined4 *)(param_1 + 0xdc) = 0x5a;
  Actor_StartFade(param_1,1,0xffffffff,4);
  *(uint *)(param_1 + 0x40) = *(uint *)(param_1 + 0x40) & 0xfffeffff;
  Actor_SpawnReappearEffect(param_1);
  if ((*(int *)(param_1 + 0x934) != 0) &&
     ((*(uint *)(*(int *)(param_1 + 0x934) + 0x40) & 0x30000) != 0)) {
    Actor_StartFade(param_1,1,0xffffffff,4);
    *(uint *)(param_1 + 0x40) = *(uint *)(param_1 + 0x40) & 0xfffeffff;
    Actor_SpawnReappearEffect(*(undefined4 *)(param_1 + 0x934));
  }
  return;
}
