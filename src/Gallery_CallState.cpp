#include "game/gallery_funcs.h"

struct O;
typedef void (O::*Fn)();

void Gallery_CallState(const void *f, GalleryScreen *galleryScreen)
{
    if (*((const Fn *)f))
        (((O *)galleryScreen)->**((const Fn *)f))();
}
