typedef unsigned char undefined; typedef unsigned char undefined1; typedef unsigned short undefined2;
typedef unsigned int undefined3; typedef unsigned int undefined4; typedef unsigned long long undefined8;
typedef unsigned char byte; typedef unsigned char uchar; typedef unsigned short ushort; typedef unsigned int uint;
typedef unsigned long ulong; typedef long long longlong; typedef unsigned long long ulonglong;
typedef unsigned char bool; typedef int code(); typedef unsigned short word; typedef unsigned int dword;
void func_088085CC(int param_1);
void func_0880A838(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4);

void func_0880AA50(int param_1)

{
  *(undefined4 *)(param_1 + 0xdc) = 0x5a;
  func_0880A838(param_1,1,0xffffffff,4);
  *(uint *)(param_1 + 0x40) = *(uint *)(param_1 + 0x40) & 0xfffeffff;
  func_088085CC(param_1);
  if ((*(int *)(param_1 + 0x934) != 0) &&
     ((*(uint *)(*(int *)(param_1 + 0x934) + 0x40) & 0x30000) != 0)) {
    func_0880A838(param_1,1,0xffffffff,4);
    *(uint *)(param_1 + 0x40) = *(uint *)(param_1 + 0x40) & 0xfffeffff;
    func_088085CC(*(undefined4 *)(param_1 + 0x934));
  }
  return;
}
