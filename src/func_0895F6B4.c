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
void func_088FE7C8(void *, float);
void func_088FE7D0(void *, float);
void func_088FE7D8(void *, float);
void func_0895F6B4(float param_1, int param_2, int param_3)
{
  uint *puVar1;
  uint *p0;
  puVar1 = (uint *) ((*((int *) (param_2 + 8))) + (param_3 * 0x6c0));
  if ((puVar1 != ((uint *) 0x0)) && ((p0, ((*puVar1) & 1) != 0)))
  {
    func_088FE7C8(puVar1 + 4, param_1);
    func_088FE7D0(puVar1 + 4, param_1);
    func_088FE7D8(puVar1 + 4, param_1);
  }
  return;
}
