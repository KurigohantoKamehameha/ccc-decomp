#include "game/actor.h"

union Out { struct { unsigned char r, g, b, a; }; int v; };

inline void Set(Actor *s, int v) { s->resource.flags |= 0x80; s->resource.color = v; }
extern "C" void Actor_UpdateTint(Actor *s)
{
    if (s->tintMode) {
        int cur = ++s->tintTime;
        int total = s->tintLength;
        if (cur < total) {
            Out c;
            c.r = (unsigned)(s->tintFrom >> 0 & 0xFF) + (int)((s->tintTo >> 0 & 0xFF) - (unsigned)(s->tintFrom >> 0 & 0xFF)) / (float)total * cur;
            c.g = (unsigned)(s->tintFrom >> 8 & 0xFF) + (int)((s->tintTo >> 8 & 0xFF) - (unsigned)(s->tintFrom >> 8 & 0xFF)) / (float)total * cur;
            c.b = (unsigned)(s->tintFrom >> 16 & 0xFF) + (int)((s->tintTo >> 16 & 0xFF) - (unsigned)(s->tintFrom >> 16 & 0xFF)) / (float)total * cur;
            c.a = (unsigned)(s->tintFrom >> 24 & 0xFF) + (int)((s->tintTo >> 24 & 0xFF) - (unsigned)(s->tintFrom >> 24 & 0xFF)) / (float)total * cur;
            Set(s, c.v);
        } else {
            if (s->tintMode == 2)
                s->tintMode = 0;
            if (s->tintMode != 3) {
                s->resource.color = 0xFF9B9B9B;
                s->resource.flags |= 0x80;
            } else
                Set(s, s->tintTo);
        }
    }
}
