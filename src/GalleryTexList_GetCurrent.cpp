#include "game/gallery_tex_list.h"

extern "C" int GalleryTexList_GetCurrent(GalleryTexList *list)
{
    return list->textures[list->current];
}
