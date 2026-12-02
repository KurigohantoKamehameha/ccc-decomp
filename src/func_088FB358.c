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
int func_088FDE60();
int func_088FEF5C();
int func_08900EC0();
int File_Load();
int sceKernelDcacheWritebackRange();
void func_088FB358(uint *param_1, undefined4 param_2, uint param_3, undefined1 param_4)
{
  uint uVar1;
  undefined4 uVar2;
  undefined4 local_20;
  uint new_var;
  uVar2 = 0;
  if (((param_3 ^ 0) & 0x4000) != 0)
  {
    uVar2 = 4;
  }
  uVar1 = File_Load(param_2, uVar2, &local_20, 0xffffffff, 0, 0);
  param_1[1] = uVar1;
  new_var = *param_1;
  *param_1 = new_var | param_3;
  *((undefined1 *) (param_1 - -0x8a)) = param_4;
  func_08900EC0(param_1);
  if (((*param_1) & 2) != 0)
  {
    func_088FDE60(param_1);
  }
  func_088FEF5C(param_1, param_4);
  sceKernelDcacheWritebackRange(param_1[1], local_20);
  return;
}
