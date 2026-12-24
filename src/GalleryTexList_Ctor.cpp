#include "game/gallery_tex_list_funcs.h"

void *GalleryTexList_Ctor(void *list, int b, int c, int d)
{
    GalleryTexList_Clear((GalleryTexList *)list);
    return list;
}
