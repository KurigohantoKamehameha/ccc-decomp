#include "game/funcs.h"
#include "game/name_entry.h"

extern "C" {
extern void NameEntry_SetParam(void *, NameEntryParams *);

void NameEntry_MoveGivenNameCursorRight(NameEntry *screen)
{
    if (screen->givenCursor + 1 < 4) {
        NameEntryParams r;
        int i;
        Se_Play(10);
        r.index = screen->params.index;
        for (i = 0; i < 12; ++i)
            r.givenName[i] = screen->params.givenName[i];
        for (i = 0; i < 12; ++i)
            r.familyName[i] = screen->params.familyName[i];
        for (i = 0; i < 12; ++i)
            r.nickName[i] = screen->params.nickName[i];
        r.tableColumn = screen->params.tableColumn;
        r.tableRow = screen->params.tableRow;
        ++screen->givenCursor;
        NameEntry_SetParam(((char *)&screen->state), &r);
    }
}
}
