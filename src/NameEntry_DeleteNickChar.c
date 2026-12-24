#include "game/name_request.h"

void NameEntry_DeleteNickChar(NameScreen *s)
{
    if (s->nick >= 0) {
        NameRequest request;
        int i;
        request.index = s->request.index;
        for (i = 0; i < 12; ++i)
            request.last[i] = s->request.last[i];
        for (i = 0; i < 12; ++i)
            request.first[i] = s->request.first[i];
        for (i = 0; i < 12; ++i)
            request.nick[i] = s->request.nick[i];
        request.x = s->request.x;
        request.y = s->request.y;
        memcpy(&request.nick[s->nick * 2], g_NameEntryBlankChar, 2);
        --s->nick;
        if (s->nick < 0) {
            s->nick = 0;
        } else if (s->nick == 3 && memcmp(&request.nick[3], g_NameEntryBlankChar, 2) != 0) {
            memcpy(&request.nick[s->nick * 2], g_NameEntryBlankChar, 2);
            --s->nick;
        }
        NameEntry_SetParam(s->state, &request);
        Se_Play(5);
    }
}
