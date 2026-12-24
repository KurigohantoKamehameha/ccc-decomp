#include "game/actor.h"

inline void StepFade(ActorFade &fade)
{
    if (fade.state != 0 && fade.state == 1) {
        int t = fade.time + 1;
        fade.time = t;
        if (t < fade.length) {
            int n = fade.length * t;
            if (n > 0) {
                float f = n;
                fade.cur.c.r = (int)(fade.from.c.r + (fade.to.c.r - fade.from.c.r) / (float)f);
                fade.cur.c.g = (int)(fade.from.c.g + (fade.to.c.g - fade.from.c.g) / (float)f);
                fade.cur.c.b = (int)(fade.from.c.b + (fade.to.c.b - fade.from.c.b) / (float)f);
                fade.cur.c.a = (int)(fade.from.c.a + (fade.to.c.a - fade.from.c.a) / (float)f);
            }
        } else {
            fade.cur.v = fade.to.v;
        }
    }
}

extern "C" void Actor_UpdatePartFades(Actor *);

extern "C" void Actor_UpdateFade(Actor *actor)
{
    StepFade(actor->fade);
    if (actor->fade.state == 1) {
        actor->resource.alpha = (int)(actor->fade.cur.c.a / 255.0f * (1.0f - actor->fadeStep / 5.0f) * 255.0f);
        actor->resource.flags |= 0x40;
        if (actor->fade.time >= actor->fade.length)
            actor->fade.state = 0;
    }
    Actor_UpdatePartFades(actor);
}
