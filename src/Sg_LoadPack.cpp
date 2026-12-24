#include "game/screen_state.h"
#include "game/sg.h"
#include "game/state_prop.h"
#include "game/sg_funcs.h"
#include "game/pak_funcs.h"

extern "C" char s_pack_sg[1];
extern "C" const ScreenStateFunc Sg_LoadAssets_method;

void Sg_LoadPack(Sg *sg)
{
    switch (sg->state.phase) {
    case 0:
        Pak_Request(s_pack_sg, 0, -1, 0, 0);
        Sg_SetPhase(&sg->state, 1);
        break;
    case 1:
        if (!Pak_PendingCount())
            Sg_SetState(&sg->state, Sg_LoadAssets_method, false);
        break;
    }
}
