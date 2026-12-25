#include "game/gallery_screen.h"
#include "game/state_of.h"

extern "C" ScreenStateFunc D_089B6298;

extern "C" StateOf<GalleryScreenParams> *GalleryState_Ctor(StateOf<GalleryScreenParams> *s)
{
    s->state.current = D_089B6298;
    s->state.previous = D_089B6298;
    s->state.phase = 0;
    s->params.column = 0;
    s->params.row = 0;
    s->params.image = 0;
    s->params.motion = 0;
    s->params.option = 0;
    s->params.index = 0;
    s->params.voice = -1;
    s->params.active = 1;
    s->params.variant = 0;
    return s;
}
