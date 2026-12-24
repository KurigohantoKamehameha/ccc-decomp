#include "game/name_request.h"

extern int MenuInput_IsSelectPressed(int);
extern int sprintf(char *, const char *, ...);
extern const char D_089B847C[1], D_089B8488[1], D_089B8494[1], D_089B84A0[1], NameEntry_UpdateConfirm_method[1];
extern void NameEntry_SetState(void *, const char *, void *);

void NameEntry_SetDefaultNames(NameScreen *s)
{
    if (MenuInput_IsSelectPressed(1)) {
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
        sprintf(request.last, D_089B847C);
        sprintf(request.first, D_089B8488);
        if (request.index == 0)
            sprintf(request.nick, D_089B8494);
        else
            sprintf(request.nick, D_089B84A0);
        NameEntry_SetParam(s->state, &request);
        NameEntry_SetState(s->state, NameEntry_UpdateConfirm_method, 0);
    }
}
