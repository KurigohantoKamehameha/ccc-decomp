#include "game/funcs.h"
extern "C" {
#include "game/pad.h"
unsigned char func_0890E9E8(Pad *, int);
}

static inline unsigned char Released(Pad *pad, int i) { return pad->btn[i].pressed == 0; }

extern "C" int func_088BACA4(int *cur, int max, int min, unsigned char wrap)
{
    int r = 0;
    if (max <= 0) return r;
    int old = *cur;
    Pad *pad = &g_Pad;
    unsigned char next = Released(pad, 4);
    unsigned char nextRepeat = func_0890E9E8(pad, 4);
    unsigned char prev = Released(pad, 2);
    unsigned char prevRepeat = func_0890E9E8(pad, 2);
    if (next | nextRepeat) {
        if (++*cur >= max + 1) *cur = next ? (wrap ? min : max) : max;
        r = 2;
        if (old != *cur) Se_Play(2);
    } else if (prev | prevRepeat) {
        if (--*cur < 0) *cur = prev ? (wrap ? max : min) : min;
        r = 1;
        if (old != *cur) Se_Play(2);
    }
    return r;
}
