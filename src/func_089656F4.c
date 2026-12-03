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
extern int D_08A2B600;
int Mem_NewArray();
int memset();
void func_089656F4(int param_1)
{
  uint p0;
  if (param_1 > 0)
  {
    p0 = param_1 << 2;
    D_08A2B5F0 = Mem_NewArray(p0);
    if (D_08A2B5F0 != ((undefined4 *) 0x0))
    {
      memset(D_08A2B5F0, 0, p0);
      D_08A2B5FC = param_1;
    }
    D_08A2B5F4 = Mem_NewArray(p0);
    if (D_08A2B5F4 != ((undefined4 *) 0x0))
    {
      memset(D_08A2B5F4, 0, p0);
      D_08A2B600 = param_1;
    }
  }
  return;
}
