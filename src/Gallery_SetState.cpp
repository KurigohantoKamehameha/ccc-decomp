#include "game/screen_state.h"
#include "game/gallery_funcs.h"
struct GallerySequence;
struct O;

extern "C" void Gallery_SetState(GallerySequence *gallerySequence, MethodPtr v, bool b)
{
    struct MethodPtr x, y;
    y = v;
    x = v;
    Gallery_SetStateRef((ScreenStateRef *)((O *)gallerySequence), &x, b);
}
