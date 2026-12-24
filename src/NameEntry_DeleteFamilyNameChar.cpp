#include "game/funcs.h"
#include "game/name_entry.h"

extern "C" {
extern void NameEntry_SetParam(void *, NameEntryParams *);
extern const char *g_NameEntryBlankChar;
extern void *memcpy(void *, const void *, unsigned);

void NameEntry_DeleteFamilyNameChar(NameEntry *screen)
{
    if (screen->familyCursor >= 0) {
        NameEntryParams request;
        int i;
        request.index = screen->params.index;
        for (i = 0; i < 12; ++i)
            request.givenName[i] = screen->params.givenName[i];
        for (i = 0; i < 12; ++i)
            request.familyName[i] = screen->params.familyName[i];
        for (i = 0; i < 12; ++i)
            request.nickName[i] = screen->params.nickName[i];
        request.tableColumn = screen->params.tableColumn;
        request.tableRow = screen->params.tableRow;
        memcpy(&request.familyName[screen->familyCursor * 2], g_NameEntryBlankChar, 2);
        --screen->familyCursor;
        screen->familyCursor = screen->familyCursor < 0 ? 0 : screen->familyCursor;
        NameEntry_SetParam(((char *)&screen->state), &request);
        Se_Play(5);
    }
}
}
