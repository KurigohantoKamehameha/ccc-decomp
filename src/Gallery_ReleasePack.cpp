#include "game/screen_state.h"
#include "game/gallery_screen.h"
#include "game/gallery_funcs.h"
#include "game/pak_funcs.h"
extern "C" char s_pack_gallery_pak[];
extern "C" const ScreenStateFunc Gallery_Finish_method;

void Gallery_ReleasePack(GalleryScreen *screen)
{
    Pak_Release((int)((&s_pack_gallery_pak)));
    Gallery_SetState(&screen->state, Gallery_Finish_method, 0);
}
