#include "game/name_entry.h"
#include "game/name_entry_funcs.h"
#include "game/se_funcs.h"

extern "C" {
void NameEntry_MoveFamilyNameCursorRight(NameEntry *screen)
{
    int next = screen->familyCursor + 1;
    if (next == 4)
        screen->edited = 1;
    else if (next >= 5)
        return;
    {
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
        ++screen->familyCursor;
        NameEntry_SetParam((NameEntryView *)&screen->state, (NameRequest *)&r);
    }
}
}
