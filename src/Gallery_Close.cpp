#include "game/gallery_screen.h"
#include "game/gallery_funcs.h"

extern "C" GalleryScreen *g_Gallery;

void Gallery_Close(void)
{
    if (g_Gallery) {
        g_Gallery->done = 1;
        g_Gallery = 0;
    }
}
