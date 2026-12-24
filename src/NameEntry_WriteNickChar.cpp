#include "game/name_entry.h"
#include "game/name_entry_funcs.h"
#include "game/se_funcs.h"
#include "game/se_ids.h"

extern "C" {
void NameEntry_WriteNickChar(NameEntry *screen, const char *ch)
{
    NameEntryParams r;
    int i;
    if (!ch)
        return;
    Se_Play(SE_ENTER_CHAR);
    int next = screen->nickCursor + 1;
    int offset = 6;
    if (next >= 5) {
        NameEntryParams full;
        full.index = screen->params.index;
        for (i = 0; i < 12; ++i)
            full.givenName[i] = screen->params.givenName[i];
        for (i = 0; i < 12; ++i)
            full.familyName[i] = screen->params.familyName[i];
        for (i = 0; i < 12; ++i)
            full.nickName[i] = screen->params.nickName[i];
        full.tableColumn = screen->params.tableColumn;
        full.tableRow = screen->params.tableRow;
        char lead = ch[0], trail = ch[1];
        NameEntryParams *fullPtr = &full;
        full.nickName[offset] = lead;
        full.nickName[1 + offset] = trail;
        NameEntry_SetParam((NameEntryView *)&screen->state, (NameRequest *)fullPtr);
        return;
    }
    r.index = screen->params.index;
    for (i = 0; i < 12; ++i)
        r.givenName[i] = screen->params.givenName[i];
    for (i = 0; i < 12; ++i)
        r.familyName[i] = screen->params.familyName[i];
    for (i = 0; i < 12; ++i)
        r.nickName[i] = screen->params.nickName[i];
    r.tableColumn = screen->params.tableColumn;
    r.tableRow = screen->params.tableRow;
    char lead = ch[0], trail = ch[1];
    r.nickName[2 * screen->nickCursor] = lead;
    r.nickName[2 * screen->nickCursor + 1] = trail;
    screen->nickCursor = next;
    NameEntry_SetParam((NameEntryView *)&screen->state, (NameRequest *)&r);
}
}
