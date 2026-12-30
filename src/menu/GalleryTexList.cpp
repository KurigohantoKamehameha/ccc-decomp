#include "game/gallery_tex_list.h"
#include "game/gallery_tex_list_funcs.h"

void *GalleryTexList_Ctor(void *list)
{
    GalleryTexList_Clear((GalleryTexList *)list);
    return list;
}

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

void GalleryTexList_Add(GalleryTexList *list, int textures, unsigned char flags)
{
    unsigned count = list->count;
    if (count < 4) {
        list->textures[count] = textures;
        list->flags[count] = flags;
        list->count = count + 1;
    }
}

int GalleryTexList_GetCurrent(GalleryTexList *list)
{
    return list->textures[list->current];
}
