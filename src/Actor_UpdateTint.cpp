#include "game/actor_funcs.h"

union Out {
    struct {
        unsigned char r, g, b, a;
    };

    int v;
};

inline void Set(Actor *s, int v)
{
    s->model.flags |= 0x80;
    s->model.color = v;
}

void Actor_UpdateTint(Actor *actor)
{
    if (actor->tintMode) {
        int cur = ++actor->tintTime;
        int total = actor->tintLength;
        if (cur < total) {
            Out c;
            c.r = (unsigned)(actor->tintFrom >> 0 & 0xFF) +
                  (int)((actor->tintTo >> 0 & 0xFF) - (unsigned)(actor->tintFrom >> 0 & 0xFF)) / (float)total * cur;
            c.g = (unsigned)(actor->tintFrom >> 8 & 0xFF) +
                  (int)((actor->tintTo >> 8 & 0xFF) - (unsigned)(actor->tintFrom >> 8 & 0xFF)) / (float)total * cur;
            c.b = (unsigned)(actor->tintFrom >> 16 & 0xFF) +
                  (int)((actor->tintTo >> 16 & 0xFF) - (unsigned)(actor->tintFrom >> 16 & 0xFF)) / (float)total * cur;
            c.a = (unsigned)(actor->tintFrom >> 24 & 0xFF) +
                  (int)((actor->tintTo >> 24 & 0xFF) - (unsigned)(actor->tintFrom >> 24 & 0xFF)) / (float)total * cur;
            Set(actor, c.v);
        } else {
            if (actor->tintMode == 2)
                actor->tintMode = 0;
            if (actor->tintMode != 3) {
                actor->model.color = 0xFF9B9B9B;
                actor->model.flags |= 0x80;
            } else
                Set(actor, actor->tintTo);
        }
    }
}
