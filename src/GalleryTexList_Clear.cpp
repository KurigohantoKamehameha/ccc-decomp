#include "game/gallery_tex_list.h"
#include "game/gallery_tex_list_funcs.h"

void GalleryTexList_Clear(GalleryTexList *list)
{
    for (unsigned int i = 0; i < 4; i++)
        list->textures[i] = -1;
    for (unsigned int i = 0; i < 4; i++)
        list->flags[i] = 0;
    list->f1C = 0;
    list->count = 0;
    list->current = 0;
}
