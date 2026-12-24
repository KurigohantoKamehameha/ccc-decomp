#include "game/gallery_funcs.h"
#include "game/gallery_globals.h"

extern "C" {

void Gallery_StaticInit(void)
{
    *((int *)(((signed char *)(&g_GalleryText)) + 4)) = (*((int *)(((signed char *)(&g_GalleryText)) + 0)) = 0);
}
}
