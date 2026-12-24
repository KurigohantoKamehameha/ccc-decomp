#include "game/funcs.h"
typedef unsigned char undefined; typedef unsigned char undefined1; typedef unsigned short undefined2;
typedef unsigned int undefined3; typedef unsigned int undefined4; typedef unsigned long long undefined8;
typedef unsigned char byte; typedef unsigned char uchar; typedef unsigned short ushort; typedef unsigned int uint;
typedef unsigned long ulong; typedef long long longlong; typedef unsigned long long ulonglong;
typedef unsigned char bool; typedef int code(); typedef unsigned int size_t; typedef unsigned short word; typedef unsigned int dword;
extern char s_cmn_chr_tbl_dat[1];
extern int g_CharaNameCount;
int memset();
int strcpy();

void CharaTable_Load(void)

{
  int iVar2;
  int *piVar1;
  int *piVar3;

  g_CharaNameCount = 0;
  memset(0x8b64458,0,0x500);
  piVar1 = (int *)File_Load(s_cmn_chr_tbl_dat,0,0,0xffffffff,0,0);
  if (piVar1 != (int *)0x0) {
    piVar3 = piVar1;
    iVar2 = *piVar1;
    while (iVar2 != 0) {
      strcpy((char *)(g_CharaNameCount * 5 + 0x8b64458),(char *)((int)piVar1 + iVar2));
      piVar3 = piVar3 + 1;
      g_CharaNameCount = g_CharaNameCount + 1;
      iVar2 = *piVar3;
    }
    File_Free(piVar1);
  }
  return;
}
