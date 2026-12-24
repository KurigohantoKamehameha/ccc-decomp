#include "game/gallery_funcs.h"

extern "C" {
unsigned int Gallery_IsEntryAlwaysShown(GalleryScreen *galleryScreen, int arg1, int arg2)
{
    int iVar1;

    iVar1 = Gallery_GetEntry((int)galleryScreen, arg1, arg2);
    if (((iVar1 == 0) || (*(int *)(iVar1 + 8) == 0)) || (*(int *)(*(int *)(iVar1 + 8) + 4) != 0x2ee002b)) {
        return 0;
    }
    return 1;
}
}
