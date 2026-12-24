#include "game/gallery_screen.h"
#include "game/state_of.h"

extern "C" void Gallery_SetParam(StateOf<GalleryScreenParams> *state, const GalleryScreenParams *v)
{
    if (*v != state->params) {
        GalleryScreenParams *params = &state->params;
        *params = *v;
    }
}
