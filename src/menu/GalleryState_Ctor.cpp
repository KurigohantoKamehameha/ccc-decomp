#include "game/gallery_screen.h"
#include "game/state_of.h"

extern "C" ScreenStateFunc Gallery_NoState_method;

extern "C" StateOf<GalleryScreenParams> *GalleryState_Ctor(StateOf<GalleryScreenParams> *s)
{
    s->state.current = Gallery_NoState_method;
    s->state.previous = Gallery_NoState_method;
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
