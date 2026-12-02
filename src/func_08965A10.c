/* 0x08965A10 — matches SNC 1.2.7503.0 -O2. */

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
extern int D_08A2B5F8;
extern int D_08A2B604;
int func_088DE510();
int func_088E1B68();
void func_08965A10(void)
{
  int iVar1;
  int iVar2;
  if (D_08A2B5F8 != ((void *) 0x0))
  {
    iVar2 = 0;
    if (!D_08A2B604)
    {
    }
    iVar1 = 0;
    if (iVar2 < D_08A2B604)
    {
      do
      {
        func_088DE510(*((int **) (((int) D_08A2B5F8) + iVar1)));
        iVar2 = iVar2 + 1;
        iVar1 = iVar1 + 4;
      }
      while (iVar2 < D_08A2B604);
    }
    func_088E1B68(D_08A2B5F8);
    D_08A2B5F8 = (void *) 0x0;
    D_08A2B604 = 0;
  }
  return;
}

