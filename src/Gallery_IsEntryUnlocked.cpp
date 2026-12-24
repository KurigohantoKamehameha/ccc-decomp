#include "game/gallery_funcs.h"

int Gallery_IsEntryUnlocked(GalleryScreen *galleryScreen, int b, int idx, int d)
{
    return Gallery_CheckEntryFlags((unsigned int)galleryScreen, Gallery_GetEntry((int)galleryScreen, b, idx));
}
