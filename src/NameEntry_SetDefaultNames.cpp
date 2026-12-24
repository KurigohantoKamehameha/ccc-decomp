#include "game/name_request.h"

extern "C" {
extern int MenuInput_IsSelectPressed(int);
extern int sprintf(char *, const char *, ...);
extern const char D_089B847C[1], D_089B8488[1], D_089B8494[1], D_089B84A0[1], NameEntry_UpdateConfirm_method[1];
extern void NameEntry_SetState(void *, const char *, void *);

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
        NameEntry_SetParam(screen->state, &request);
        NameEntry_SetState(screen->state, NameEntry_UpdateConfirm_method, 0);
    }
}
}
