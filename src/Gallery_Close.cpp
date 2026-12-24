#include "game/gallery_screen.h"

extern "C" GalleryScreen *g_Gallery;

extern "C" void Gallery_Close(void)
{
    if (g_Gallery) {
        g_Gallery->done = 1;
        g_Gallery = 0;
    }
}
