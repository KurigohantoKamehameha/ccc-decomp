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
extern int g_EnemyAtkTbl;
int memset();
int memcpy();
undefined4 func_088245E8(undefined4 *param_1, int param_2)
{
  int new_var;
  if (param_2 < 0x96)
  {
    memset(param_1, 0, 0x36);
    return 0;
  }
  new_var = -0x96;
  memcpy(param_1, (void *) (g_EnemyAtkTbl + ((param_2 + new_var) * 0x36)), 0x36);
  return 1;
}
