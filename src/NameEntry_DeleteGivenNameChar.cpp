#include "game/name_request.h"

extern "C" {
extern void NameEntry_DeleteFamilyNameChar(NameScreen *);

void NameEntry_DeleteGivenNameChar(NameScreen *screen)
{
    if (screen->last == 0) {
        screen->nextField = 0;
    } else if (screen->last < 0) {
        screen->nextField = 0;
        return;
    }
    {
        NameRequest request;
        int i;
        request.index = screen->request.index;
        for (i = 0; i < 12; ++i)
            request.last[i] = screen->request.last[i];
        for (i = 0; i < 12; ++i)
            request.first[i] = screen->request.first[i];
        for (i = 0; i < 12; ++i)
            request.nick[i] = screen->request.nick[i];
        request.x = screen->request.x;
        request.y = screen->request.y;
        memcpy(&request.last[screen->last * 2], g_NameEntryBlankChar, 2);
        --screen->last;
        if (screen->last < 0) {
            screen->last = 0;
            NameEntry_DeleteFamilyNameChar(screen);
        } else if (screen->last == 3 && memcmp(&request.last[3], g_NameEntryBlankChar, 2) != 0) {
            memcpy(&request.last[screen->last * 2], g_NameEntryBlankChar, 2);
            --screen->last;
        }
        NameEntry_SetParam(screen->state, &request);
        Se_Play(5);
    }
}
}
