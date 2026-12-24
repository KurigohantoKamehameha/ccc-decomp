#include "game/look_at_funcs.h"

struct Ax {
    float cur;
    char p4[8];
    int time, elapsed;
    float from, to, off;
    int mode;
    char p24[0xC];
};

struct S0 {
    char p[0x10];
    struct Ax a[2];
    char q[0x160];
    float d[2];
    char p1D8[0x38];
    float targetX, targetY, targetZ;
    int f21C, state;
    char p224[0x1D];
    unsigned char active;
};

inline void Start(struct Ax *a, float to, int time, int mode, const float &d)
{
    a->elapsed = 0;
    a->time = time;
    a->mode = mode;
    a->from = a->cur;
    a->to = to;
    a->off = d + a->cur;
}

void LookAt_SetAngles(ActorMotion *actorMotion, int time, int mode, float x, float y, float z)
{
    S0 *s = (S0 *)actorMotion;
    int k = 3;
    s->targetX = x;
    s->targetY = y;
    s->targetZ = z;
    s->state = k;
    s->active = 1;
    float tx = x;
    Start(&s->a[0], tx, time, mode, s->d[0]);
    float ty = y;
    Start(&s->a[1], ty, time, mode, s->d[1]);
    if (time <= 0) {
        s->a[0].cur = tx;
        s->a[1].cur = ty;
    }
}
