#include "game/gallery_funcs.h"

extern "C" {
extern int g_GalleryText;

void Gallery_StaticInit(void)
{
    *((int *)(((signed char *)(&g_GalleryText)) + 4)) = (*((int *)(((signed char *)(&g_GalleryText)) + 0)) = 0);
}
}
