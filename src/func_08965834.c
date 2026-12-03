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
extern int D_08A2B5F0;
extern int D_08A2B5F4;
extern int D_08A2B5FC;
int func_088DE510();
int File_Free();
void func_08965834(void)
{
  int iVar1;
  int iVar2;
  iVar2 = 0;
  if (iVar2 < D_08A2B5FC)
  {
    iVar1 = 0;
    do
    {
      if ((*((void **) (D_08A2B5F4 + iVar1))) != ((void *) 0x0))
      {
        File_Free(*((void **) (D_08A2B5F4 + iVar1)));
        *((undefined4 *) (D_08A2B5F4 + iVar1)) = 0;
      }
      if ((*((int **) (D_08A2B5F0 + iVar1))) != ((int *) 0x0))
      {
        func_088DE510(*((int **) (D_08A2B5F0 + iVar1)));
        *((undefined4 *) (D_08A2B5F0 + iVar1)) = 0;
      }
      iVar2 = iVar2 + 1;
      iVar1 = iVar1 + 4;
    }
    while (iVar2 < D_08A2B5FC);
  }
  return;
}
