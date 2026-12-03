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
undefined4 CharaRes_AllReady(void);
undefined4 func_08889CA8(void);
void func_0888B3C0(int param_1);
undefined4 Event_Get(void);
void func_088D7D54(undefined4 param_1);
void func_0891C164(int param_1);
void func_089615D8(void);
void func_0896771C(int param_1)
{
  int iVar1;
  int new_var;
  undefined4 uVar2;
  iVar1 = CharaRes_AllReady();
  if (iVar1 != 0)
  {
    iVar1 = Event_Get();
    if (iVar1 == 0)
    {
      func_0891C164(param_1 + 0x80);
      iVar1 = *((int *) (param_1 + 0x4c));
    }
    else
    {
      uVar2 = Event_Get();
      func_088D7D54(uVar2);
      iVar1 = *((int *) (param_1 + 0x4c));
    }
    new_var = iVar1;
    if (new_var < 8)
    {
      if (iVar1 < 7)
      {
        return;
      }
    }
    else
      if (new_var != 0xd)
    {
      return;
    }
    func_089615D8();
    uVar2 = func_08889CA8();
    func_0888B3C0(uVar2);
  }
  return;
}
