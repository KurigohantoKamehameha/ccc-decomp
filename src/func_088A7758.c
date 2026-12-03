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
extern char D_089BA520[1];
extern int g_Sound;
int Sound_PlayVoice(int param_1, int param_2, int param_3, char param_4, int param_5, int param_6);
int rand(void);
void func_088A7758(void)
{
  unsigned int new_var;
  int iVar1;
  iVar1 = rand();
  new_var = 0;
  Sound_PlayVoice(g_Sound, *((undefined4 *) ((((((((iVar1 * 0x343fd) + 0x269ec3U) >> 0x10) & 0x7fff) & 0xFFFF) % 5) * 4) + ((int) D_089BA520))), 1, new_var, 0, 0x7f);
  return;
}
