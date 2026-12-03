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
extern char D_089AC5A8[1];
extern char D_089AC5C0[1];
int CharaPack_Request();
int sprintf();
int memset();
void CharaPack_RequestByName(int param_1, int param_2, int param_3)
{
  undefined1 auStack_110[256];
  memset(auStack_110, 0, 0xff);
  if (!(param_3 == (-1)))
  {
    sprintf(auStack_110, D_089AC5A8, (param_2 * 5) + 0x8b64458, *((undefined4 *) (param_1 + 0x88)));
  }
  else
  {
    sprintf(auStack_110, D_089AC5C0, ((*((int *) (param_1 + 0x7c))) * 5) + 0x8b64458);
  }
  *((int *) (param_1 + 0x7c)) = param_2;
  *((undefined1 *) (param_1 + 0xaf)) = 1;
  CharaPack_Request(param_1);
  *((undefined4 *) (param_1 + 0x70)) = 2;
  return;
}
