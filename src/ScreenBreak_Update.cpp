#include "game/screen_break.h"
#include "game/screen_break_funcs.h"
#include "game/screen_fx_funcs.h"
#include "game/screen_break_globals.h"

extern "C" {

void ScreenBreak_Update(void)
{
    ScreenBreak *s = &g_ScreenBreak;
    signed char f = s->flags;
    if (!(f & 1) || !g_ScreenBreak.work)
        return;
    s->frame++;
    s->totalFrames++;
    if (s->duration < s->frame || (f & 0x10)) {
        ScreenFx_Stop();
        return;
    }
    if (s->holdFrames < s->frame) {
        s->flags = f | 4;
        if (!(s->flags & 8))
            s->frame--;
    }
    switch (s->kind) {
    case 0:
        ScreenBreak_UpdateQuads();
        break;
    case 1:
        ScreenBreak_UpdateShards();
        break;
    }
    ScreenBreak_UpdateMatrices();
}
}
