#include "game/screen_state.h"
#include "game/osioki.h"
#include "game/osioki_funcs.h"
#include "game/pak_funcs.h"

extern "C" {
extern const char s_pack_osioki[1];
extern const ScreenStateFunc Osioki_LoadAssets_method;

void Osioki_LoadPack(Osioki *osioki)
{
    switch (osioki->state.phase) {
    case 0:
        Pak_Request(s_pack_osioki, 0, -1, 0, 0);
        Pak_Request(Osioki_MakePakPath(osioki, osioki->charaId, 0), 0, -1, 0, 0);
        Osioki_SetPhase(&osioki->state, 1);
        break;
    case 1:
        if (!Pak_PendingCount())
            Osioki_SetState(&osioki->state, Osioki_LoadAssets_method, 0);
        break;
    }
}
}
