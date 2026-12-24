#include "game/funcs.h"
#include "game/name_entry.h"
typedef unsigned char undefined; typedef unsigned char undefined1; typedef unsigned short undefined2;
typedef unsigned int undefined3; typedef unsigned int undefined4; typedef unsigned long long undefined8;
typedef unsigned char byte; typedef unsigned char uchar; typedef unsigned short ushort; typedef unsigned int uint;
typedef unsigned long ulong; typedef long long longlong; typedef unsigned long long ulonglong;
typedef unsigned char bool; typedef int code(); typedef unsigned short word; typedef unsigned int dword;
void NameEntry_MoveFamilyNameCursorLeft(int param_1);

void NameEntry_MoveGivenNameCursorLeft(NameEntry *param_1)

{
  int iVar1;

  if (param_1->givenCursor == 0) {
    param_1->f340 = 0;
  }
  else if (param_1->givenCursor < 0) {
    param_1->f340 = 0;
    return;
  }
  Se_Play(10);
  iVar1 = param_1->givenCursor + -1;
  param_1->givenCursor = iVar1;
  if (iVar1 < 0) {
    param_1->givenCursor = 0;
    NameEntry_MoveFamilyNameCursorLeft(param_1);
  }
  return;
}
