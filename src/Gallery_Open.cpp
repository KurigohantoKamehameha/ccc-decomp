#include "game/funcs.h"
#include "game/gallery_screen.h"
extern "C" struct GalleryScreen *g_Gallery;
extern "C" void Gallery_Ctor(struct GalleryScreen *);

extern "C" bool Gallery_Open(void)
{
    if (!g_Gallery) {
        struct GalleryScreen *r = 0;
        struct GalleryScreen *p = (struct GalleryScreen *)Mem_New(0x1E0);
        if (p) {
            Gallery_Ctor(p);
            r = p;
        }
        g_Gallery = r;
    }
    return g_Gallery != 0;
}
