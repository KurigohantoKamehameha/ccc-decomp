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
typedef unsigned short word;
typedef unsigned int dword;
extern int D_08A28C78;
void func_08893FE4(int param_1)
{
  if (D_08A28C78 != 0)
  {
    if (!(param_1 == 0))
    {
      *((uint *) (D_08A28C78 + 0x4c)) = (*((uint *) (D_08A28C78 + 0x4c))) | 1;
      if (param_1 == 2)
      {
        *((uint *) (D_08A28C78 + 0x4c)) = (*((uint *) (D_08A28C78 + 0x4c))) | 2;
      }
    }
    else
    {
      *((uint *) (D_08A28C78 + 0x4c)) = (*((uint *) (D_08A28C78 + 0x4c))) & 0xfffffffd;
      if (param_1)
      {
      }
      *((uint *) (D_08A28C78 + 0x4c)) = (*((uint *) (D_08A28C78 + 0x4c))) & 0xfffffffe;
    }
    *((undefined4 *) (D_08A28C78 + 0x50)) = 0;
  }
  return;
}
