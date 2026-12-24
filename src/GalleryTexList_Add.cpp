#include "game/gallery_tex_list.h"
#include "game/gallery_tex_list_funcs.h"

void GalleryTexList_Add(GalleryTexList *list, int textures, unsigned char flags)
{
    unsigned n = list->count;
    if (n < 4) {
        list->textures[n] = textures;
        list->flags[n] = flags;
        list->count = n + 1;
    }
}
