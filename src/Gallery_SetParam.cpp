#include "game/gallery_screen.h"
#include "game/state_of.h"
#include "game/gallery_funcs.h"

void Gallery_SetParam(ScreenState *state, const GalleryScreenParams *galleryScreenParams)
{
    if (*galleryScreenParams != ((StateOf<GalleryScreenParams> *)state)->params) {
        GalleryScreenParams *params = &((StateOf<GalleryScreenParams> *)state)->params;
        *params = *galleryScreenParams;
    }
}
