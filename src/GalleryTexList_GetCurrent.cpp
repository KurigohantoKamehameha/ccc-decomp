#include "game/gallery_tex_list.h"
#include "game/gallery_tex_list_funcs.h"

int GalleryTexList_GetCurrent(GalleryTexList *list)
{
    return list->textures[list->current];
}
