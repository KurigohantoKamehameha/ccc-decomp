#include "game/screen_state.h"
struct GallerySequence;
struct O;
extern "C" void Gallery_SetStateRef(struct O *, const struct MethodPtr *, bool);

extern "C" void Gallery_SetState(GallerySequence *gallerySequence, MethodPtr v, bool b)
{
    struct MethodPtr x, y;
    y = v;
    x = v;
    Gallery_SetStateRef((O *)gallerySequence, &x, b);
}
