#include "game/funcs.h"
#include "game/name_entry.h"
typedef unsigned char undefined; typedef unsigned char undefined1; typedef unsigned short undefined2;
typedef unsigned int undefined3; typedef unsigned int undefined4; typedef unsigned long long undefined8;
typedef unsigned char byte; typedef unsigned char uchar; typedef unsigned short ushort; typedef unsigned int uint;
typedef unsigned long ulong; typedef long long longlong; typedef unsigned long long ulonglong;
typedef unsigned char bool; typedef int code(); typedef unsigned short word; typedef unsigned int dword;
void NameEntry_MoveFamilyNameCursorLeft(int param_1);

void NameEntry_MoveGivenNameCursorLeft(NameEntry *entry)
{
  int iVar1;

  if (entry->givenCursor == 0) {
    entry->f340 = 0;
  }
  else if (entry->givenCursor < 0) {
    entry->f340 = 0;
    return;
  }
  Se_Play(10);
  iVar1 = entry->givenCursor + -1;
  entry->givenCursor = iVar1;
  if (iVar1 < 0) {
    entry->givenCursor = 0;
    NameEntry_MoveFamilyNameCursorLeft(entry);
  }
  return;
}
