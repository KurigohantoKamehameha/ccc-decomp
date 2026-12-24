#include "game/name_request.h"
#include "game/libc_funcs.h"
#include "game/name_entry_funcs.h"
#include "game/se_funcs.h"
#include "game/se_ids.h"

extern "C" {
void NameEntry_DeleteNickChar(NameScreen *screen)
{
    if (screen->nick >= 0) {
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
        memcpy(&request.nick[screen->nick * 2], g_NameEntryBlankChar, 2);
        --screen->nick;
        if (screen->nick < 0) {
            screen->nick = 0;
        } else if (screen->nick == 3 && memcmp(&request.nick[3], g_NameEntryBlankChar, 2) != 0) {
            memcpy(&request.nick[screen->nick * 2], g_NameEntryBlankChar, 2);
            --screen->nick;
        }
        NameEntry_SetParam((NameEntryView *)screen->state, &request);
        Se_Play(SE_CANCEL);
    }
}
}
