#include "game/gallery_tex_list.h"

extern "C" void GalleryTexList_Add(struct GalleryTexList *list, int v, unsigned char b)
{
    unsigned n = list->count;
    if (n < 4) {
        list->textures[n] = v;
        list->flags[n] = b;
        list->count = n + 1;
    }
}
