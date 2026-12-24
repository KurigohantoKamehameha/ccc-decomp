#include "game/screen_state.h"
#include "game/gallery_screen.h"
#include "game/state_prop.h"
#include "game/gallery_funcs.h"
#include "game/pak_funcs.h"

extern "C" char s_pack_gallery[1];
extern "C" const ScreenStateFunc Gallery_LoadAssets_method;

void Gallery_LoadPack(GalleryScreen *screen)
{
    switch (screen->state.phase) {
    case 0:
        Pak_Request(s_pack_gallery, 0, -1, 0, 0);
        Gallery_SetPhase(&screen->state, 1);
        break;
    case 1:
        if (!Pak_PendingCount())
            Gallery_SetState(&screen->state, Gallery_LoadAssets_method, false);
        break;
    }
}
