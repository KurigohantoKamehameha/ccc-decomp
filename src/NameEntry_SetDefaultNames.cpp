#include "game/screen_state.h"
#include "game/name_request.h"
#include "game/menu_input_funcs.h"
#include "game/libc_funcs.h"
#include "game/name_entry_funcs.h"

extern "C" {
extern const char D_089B847C[1], D_089B8488[1], D_089B8494[1], D_089B84A0[1];
extern const ScreenStateFunc NameEntry_UpdateConfirm_method;

void NameEntry_SetDefaultNames(NameScreen *screen)
{
    if (MenuInput_IsSelectPressed(1)) {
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
        sprintf(request.last, D_089B847C);
        sprintf(request.first, D_089B8488);
        if (request.index == 0)
            sprintf(request.nick, D_089B8494);
        else
            sprintf(request.nick, D_089B84A0);
        NameEntry_SetParam((NameEntryView *)screen->state, &request);
        NameEntry_SetState((ScreenState *)screen->state, NameEntry_UpdateConfirm_method, 0);
    }
}
}
