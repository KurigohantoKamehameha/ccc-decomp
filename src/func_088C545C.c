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
typedef unsigned int size_t;
typedef unsigned short word;
typedef unsigned int dword;
extern int g_Sound;
int func_08805944();
int Sound_PlaySeIndex();
void func_088C545C(int param_1)
{
  undefined4 uVar1;
  int iVar2;
  iVar2 = -1;
  if ((*((int *) ((*((int *) (param_1 + 0x48))) + 0x20))) == 0xe00)
  {
    uVar1 = func_08805944();
    switch (uVar1)
    {
      case 1:
        iVar2 = 0x7d;
        break;

      case 2:
        iVar2 = 0x7f;
        break;

 if (0) { }
      case 3:
        iVar2 = 0x81;
        break;

      case 4:
        iVar2 = 0x83;
        break;

      case 5:
        iVar2 = 0x85;
        break;

      case 6:
        iVar2 = 0x87;
        break;

      case 7:
        iVar2 = 0x89;

    }

    if (iVar2 != (-1))
    {
      Sound_PlaySeIndex(g_Sound, iVar2, uVar1 = '\0', 0, 0x7f, 0x40);
    }
  }
  return;
}
