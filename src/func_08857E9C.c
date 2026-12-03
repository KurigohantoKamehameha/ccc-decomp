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
int Chunk_Find();
int func_08873E34();
int func_08874024();
int func_0887402C();
int func_08874300();
int Sound_PlaySeIndex();
void func_08857E9C(int param_1)
{
  int new_var;
  int iVar1;
 new_var = 1; if (new_var) { } if (1) { } if (new_var) { }
  iVar1 = Chunk_Find(param_1 + 0x710, 4);
  param_1 = param_1 + 0x5e0;
  if (iVar1 != 0)
  {
    func_08874024(param_1, 1);
    func_0887402C(param_1, 4);
    func_08873E34(param_1, iVar1, 0);
    func_08874300(param_1);
    Sound_PlaySeIndex(g_Sound, 0x1e, new_var, 0, 0x7f, 0x40);
  }
  return;
}
