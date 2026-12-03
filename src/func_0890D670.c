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
int memcpy();
size_t func_0890D670(int param_1, uint param_2, void *param_3, int param_4, size_t param_5)
{
  uint new_var;
  void *new_var2;
  if (param_1 == 0)
  {
    return 0;
  }
  new_var2 = (void *) (param_1 + param_4);
  if (param_2 < (param_4 + param_5))
  {
    new_var = param_2;
    param_5 = param_5 - ((param_4 + param_5) - new_var);
  }
  memcpy(param_3, new_var2, param_5);
  return param_5;
}
