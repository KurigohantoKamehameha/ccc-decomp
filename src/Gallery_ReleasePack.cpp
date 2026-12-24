extern "C" {
void Pak_Release(int);
}
#include "game/gallery_screen.h"
extern "C" char s_pack_gallery_pak[];
extern "C" char Gallery_Finish_method[];
extern "C" int Gallery_SetState(void *, void *, int);

extern "C" int Gallery_ReleasePack(GalleryScreen *screen)
{
    Pak_Release((int)((&s_pack_gallery_pak)));
    int result = Gallery_SetState(((char *)&screen->state), (&Gallery_Finish_method), 0);
    return result;
}
