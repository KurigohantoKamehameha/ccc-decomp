#include "game/ref.h"


typedef struct GuCtx
{
    int f0;
    REF(unsigned) stall;
    REF(unsigned) current;
    int fC;
    int f10;
    char pad0[128];
    int f94;
    int f98;
    int f9C;
    int fA0;
    int fA4;
    int scissor_enable;
    int sx0;
    int sy0;
    int sx1;
    int sy1;
    int fBC;
    int fC0;
    int fC4;
    int fC8;
    int fCC;
    int fD0;
    int fD4;
    int near_plane;
    int far_plane;
    int depth_offset;
    int fragment_2x;
    int tfx;
    int tcc;
    int proj;
    int mapmode;
    int parent;
} GuCtx;
static inline void sendCommandi(GuCtx *c, int cmd, int argument)
{
    *(c->current++) = (cmd << 24) | argument;
}

static inline void sendCommandf(GuCtx *c, int cmd, float argument)
{
    union
    {
        float f;
        unsigned i;
    } t;
    t.f = argument;
    *(c->current++) = (t.i >> 8) | (cmd << 24);
}

void sceGupDepthRange(GuCtx *c, int n, int f)
{
    int lo;
    int hi;
    int offset;
    float z;
    float start;
    c->near_plane = n;
    c->far_plane = f;
    offset = c->depth_offset;
    if (n < f)
    {
        lo = n;
        hi = f;
    }
    else
    {
        lo = f;
        hi = n;
    }
    z = (float)(n + f) * 0.5f;
    start = z - (float)n;
    z = z + (float)offset;
    sendCommandf(c, 0x44, start);
    sendCommandf(c, 0x47, z);
    sendCommandi(c, 0xD6, lo);
    sendCommandi(c, 0xD7, hi);
}
