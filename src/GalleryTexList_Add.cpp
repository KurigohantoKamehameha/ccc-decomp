#include "game/gallery_tex_list.h"

extern "C" void GalleryTexList_Add(struct GalleryTexList *list, int textures, unsigned char flags)
{
    unsigned n = list->count;
    if (n < 4) {
        list->textures[n] = textures;
        list->flags[n] = flags;
        list->count = n + 1;
    }
}
