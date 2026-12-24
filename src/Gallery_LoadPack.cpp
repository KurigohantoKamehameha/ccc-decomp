#include "game/gallery_screen.h"
#include "game/state_prop.h"

extern "C" char s_pack_gallery[1];
extern "C" MethodPtr Gallery_LoadAssets_method;
extern "C" void Pak_Request(const char *, int, int, int, int);
extern "C" void Gallery_SetPhase(void *, int);
extern "C" int Pak_PendingCount(void);
extern "C" void Gallery_SetState(void *, const MethodPtr *, bool);

extern "C" void Gallery_LoadPack(struct GalleryScreen *screen)
{
    switch (screen->state.phase) {
    case 0:
        Pak_Request(s_pack_gallery, 0, -1, 0, 0);
        Gallery_SetPhase(((char *)&screen->state), 1);
        break;
    case 1:
        if (!Pak_PendingCount())
            Gallery_SetState(((char *)&screen->state), &Gallery_LoadAssets_method, false);
        break;
    }
}
