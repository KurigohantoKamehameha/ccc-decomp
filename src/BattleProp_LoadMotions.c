typedef unsigned char undefined; typedef unsigned char undefined1; typedef unsigned short undefined2;
typedef unsigned int undefined3; typedef unsigned int undefined4; typedef unsigned long long undefined8;
typedef unsigned char byte; typedef unsigned char uchar; typedef unsigned short ushort; typedef unsigned int uint;
typedef unsigned long ulong; typedef long long longlong; typedef unsigned long long ulonglong;
typedef unsigned char bool; typedef int code(); typedef unsigned short word; typedef unsigned int dword;
undefined4 * MotionPak_Load(undefined4 param_1,char param_2);
void Model_AddMotion(int param_1,int param_2);

undefined4 BattleProp_LoadMotions(int *param_1,int param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;

  if (param_2 != 0) {
    iVar1 = MotionPak_Load(param_2,0);
    param_1[1] = iVar1;
    if ((*param_1 != 0) && (iVar1 = param_1[1], iVar1 != 0)) {
      iVar3 = 0;
      iVar2 = 0;
      if (iVar3 < *(int *)(iVar1 + 8)) {
        do {
          Model_AddMotion(*(undefined4 *)*param_1,*(int *)(iVar1 + 4) + iVar2);
          iVar1 = param_1[1];
          iVar3 = iVar3 + 1;
          iVar2 = iVar2 + 8;
        } while (iVar3 < *(int *)(iVar1 + 8));
      }
      return 1;
    }
  }
  return 0;
}
