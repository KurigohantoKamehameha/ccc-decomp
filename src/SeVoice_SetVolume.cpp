extern "C" {
typedef unsigned char undefined; typedef unsigned char undefined1; typedef unsigned short undefined2;
typedef unsigned int undefined3; typedef unsigned int undefined4; typedef unsigned long long undefined8;
typedef unsigned char byte; typedef unsigned char uchar; typedef unsigned short ushort; typedef unsigned int uint;
typedef unsigned long ulong; typedef long long longlong; typedef unsigned long long ulonglong;
 typedef int code(...); typedef unsigned int size_t; typedef unsigned short word; typedef unsigned int dword;
extern int D_08A29A98;
int SeVoice_Find(...);
int func_0899B81C(...);
int func_0899B93C(...);

void SeVoice_SetVolume(int param_1,uint param_2)

{
  int iVar1;

  iVar1 = SeVoice_Find(param_1);
  if (iVar1 != -1) {
    iVar1 = iVar1 * 0x2c;
    func_0899B81C(*(uint *)(D_08A29A98 + iVar1 + 0x18),param_2);
    func_0899B93C(*(uint *)(D_08A29A98 + iVar1 + 0x18),param_2);
    *(char *)(D_08A29A98 + iVar1 + 0x30) = (char)param_2;
  }
  return;
}

}
