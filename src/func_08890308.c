#include "game/name_request.h"

extern void func_0889020C(NameScreen *);

void func_08890308(NameScreen *s)
{
    if (s->last == 0) {
        s->nextField = 0;
    } else if (s->last < 0) {
        s->nextField = 0;
        return;
    }
    {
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
        memcpy(&request.last[s->last * 2], D_08A28C44, 2);
        --s->last;
        if (s->last < 0) {
            s->last = 0;
            func_0889020C(s);
        } else if (s->last == 3 && memcmp(&request.last[3], D_08A28C44, 2) != 0) {
            memcpy(&request.last[s->last * 2], D_08A28C44, 2);
            --s->last;
        }
        NameEntry_SetParam(s->state, &request);
        Se_Play(5);
    }
}
