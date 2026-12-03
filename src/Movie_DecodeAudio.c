typedef unsigned char undefined; typedef unsigned char undefined1; typedef unsigned short undefined2;
typedef unsigned int undefined3; typedef unsigned int undefined4; typedef unsigned long long undefined8;
typedef unsigned char byte; typedef unsigned char uchar; typedef unsigned short ushort; typedef unsigned int uint;
typedef unsigned long ulong; typedef long long longlong; typedef unsigned long long ulonglong;
typedef unsigned char bool; typedef int code(); typedef unsigned short word; typedef unsigned int dword;
void func_089183E4(int param_1,undefined4 *param_2);
undefined4 func_08918438(int param_1,int param_2);
undefined4 func_08918490(undefined4 *param_1);
int func_089184F8(int param_1);
int sceMpegAtracDecode();
int sceMpegGetAtracAu();

int Movie_DecodeAudio(undefined4 param_1,int param_2,int param_3,int param_4)

{
  int iVar1;
  undefined1 auStack_20 [4];
  undefined4 local_1c;

  iVar1 = func_089184F8(*(undefined4 *)(param_3 + 4));
  if (iVar1 == 0) {
    iVar1 = 1;
  }
  else {
    iVar1 = sceMpegGetAtracAu(param_1,*(undefined4 *)(param_2 + 8),*(undefined4 *)(param_2 + 0xc),
                         auStack_20);
    if (iVar1 == 0) {
      func_089183E4(*(undefined4 *)(param_3 + 4),&local_1c);
      iVar1 = sceMpegAtracDecode(param_1,*(undefined4 *)(param_2 + 0xc),local_1c,param_4);
      if (iVar1 == 0) {
        func_08918438(*(undefined4 *)(param_3 + 4),*(undefined4 *)(*(int *)(param_2 + 0xc) + 4));
        iVar1 = 0;
        if (param_4 == 0) {
          func_08918490(*(undefined4 *)(param_3 + 4));
          iVar1 = 0;
        }
      }
    }
  }
  return iVar1;
}
