typedef unsigned char undefined; typedef unsigned char undefined1; typedef unsigned short undefined2;
typedef unsigned int undefined3; typedef unsigned int undefined4; typedef unsigned long long undefined8;
typedef unsigned char byte; typedef unsigned char uchar; typedef unsigned short ushort; typedef unsigned int uint;
typedef unsigned long ulong; typedef long long longlong; typedef unsigned long long ulonglong;
typedef unsigned char bool; typedef int code(); typedef unsigned short word; typedef unsigned int dword;
extern int g_DungeonHud;
undefined4 Mob_Play(uint *param_1,undefined4 param_2,undefined4 param_3,int param_4);
void func_0890F1EC(int param_1,undefined1 param_2);

void func_088C1030(void)

{
  if (g_DungeonHud != 0) {
    Mob_Play(*(undefined4 *)(g_DungeonHud + 0x48),0xffffffff,2,0);
    func_0890F1EC(g_DungeonHud,1);
  }
  return;
}
