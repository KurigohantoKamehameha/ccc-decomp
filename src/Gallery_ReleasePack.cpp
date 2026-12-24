extern "C" {
void Pak_Release(int);
}
#include "game/gallery_screen.h"
extern "C" char s_pack_gallery_pak[];
extern "C" char Gallery_Finish_method[];
extern "C" int Gallery_SetState(void *, void*, int);
extern "C" int Gallery_ReleasePack(GalleryScreen *p0){ Pak_Release((int)((&s_pack_gallery_pak))); int r1 = Gallery_SetState(((char *)&p0->state), (&Gallery_Finish_method), 0); return r1; }
