#include "game/funcs.h"
#include "game/name_entry.h"

extern "C" {
void NameEntry_MoveFamilyNameCursorLeft(int param_1);

void NameEntry_MoveGivenNameCursorLeft(NameEntry *entry)
{
    int iVar1;

    if (entry->givenCursor == 0) {
        entry->edited = 0;
    } else if (entry->givenCursor < 0) {
        entry->edited = 0;
        return;
    }
    Se_Play(10);
    iVar1 = entry->givenCursor + -1;
    entry->givenCursor = iVar1;
    if (iVar1 < 0) {
        entry->givenCursor = 0;
        NameEntry_MoveFamilyNameCursorLeft((int)entry);
    }
    return;
}
}
