#include "game/gallery_screen.h"
#include "game/state_prop.h"
#include "game/gallery_funcs.h"

extern "C" char s_pack_gallery[1];
extern "C" MethodPtr Gallery_LoadAssets_method;
extern "C" void Pak_Request(const char *, int, int, int, int);
extern "C" int Pak_PendingCount(void);
extern "C" void Gallery_SetState(void *, const MethodPtr *, bool);

void Gallery_LoadPack(GalleryScreen *screen)
{
    switch (screen->state.phase) {
    case 0:
        Pak_Request(s_pack_gallery, 0, -1, 0, 0);
        Gallery_SetPhase(&screen->state, 1);
        break;
    case 1:
        if (!Pak_PendingCount())
            Gallery_SetState(((char *)&screen->state), &Gallery_LoadAssets_method, false);
        break;
    }
}
