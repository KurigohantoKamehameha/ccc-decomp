#include "game/gallery_screen.h"
#include "game/state_of.h"
struct Sequence;

extern "C" void Gallery_SetParam(Sequence *state, const GalleryScreenParams *galleryScreenParams)
{
    if (*galleryScreenParams != ((StateOf<GalleryScreenParams> *)state)->params) {
        GalleryScreenParams *params = &((StateOf<GalleryScreenParams> *)state)->params;
        *params = *galleryScreenParams;
    }
}
