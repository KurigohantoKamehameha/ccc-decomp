#include "game/event_res_funcs.h"

struct R {
    char pad[0x84];

    struct {
        int k;
        char p[0x84];
    } a[15], b[15];
};

int EventRes_HasPakId(EventRes *eventRes, int v)
{
    R *s = (R *)eventRes;
    for (int i = 0; i < 15; i++) {
        if (s->a[i].k == v)
            return 1;
        if (s->b[i].k == v)
            return 1;
    }
    return 0;
}
