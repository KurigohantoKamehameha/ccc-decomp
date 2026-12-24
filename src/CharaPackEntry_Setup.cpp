#include "game/save.h"
#include "game/chara_pack_entry.h"
#include "game/chara_pack_entry_funcs.h"
#include "game/chara_pack_funcs.h"
#include "game/event_funcs.h"
#include "game/var_funcs.h"
#include "game/chara_ids.h"
#include "game/story_vars.h"

extern "C" {
void CharaPackEntry_Setup(CharaPackInfo *request, int arg74, int arg78, int character, int kind, int arg80, int arg84,
    unsigned char argA8, int argA4, int arg90, int arg98, int variant, int arg8C, int spawn, unsigned char argA9,
    unsigned char argAA, unsigned char immediate, unsigned char skipPack, unsigned char argB0, unsigned char argB1)
{
    request->side = arg74;
    request->id = arg78;
    request->secondaryId = character;
    request->role = kind;
    request->linkId = arg80;
    request->paramIndex = arg84;
    request->params = argA4;
    request->level = arg90;
    request->f98 = arg98;
    request->costume = variant;
    request->variant = arg8C;
    request->spawn = spawn;
    request->player = argA8;
    request->quiet = argA9;
    request->force = argAA;
    request->immediate = immediate;
    request->ready = skipPack;
    request->altData = argB0;
    request->async = argB1;
    switch (character) {
    case CHARA_SAKURA:
        request->costume = Var_Get(VAR_SAKURA_COSTUME);
        break;
    case CHARA_MAN:
    case CHARA_WOMAN:
        g_Save.playerOutfit = Var_Get(VAR_PLAYER_OUTFIT);
        request->costume = g_Save.playerOutfit;
        break;
    case CHARA_SABER:
    case CHARA_ARCHER:
    case CHARA_CASTER:
    case CHARA_GILGAMESH:
        g_Save.servantCostume = Var_Get(VAR_SERVANT_COSTUME);
        if (request->secondaryId == CHARA_GILGAMESH)
            g_Save.servantCostume = g_Save.servantCostume == 1 ? 0 : g_Save.servantCostume;
        g_Save.chosenServantCostume = g_Save.servantCostume;
        request->costume = g_Save.servantCostume;
        break;
    case CHARA_RIN:
        request->costume = Var_Get(VAR_RIN_COSTUME);
        break;
    case CHARA_RANI:
        request->costume = Var_Get(VAR_RANI_COSTUME);
        break;
    case CHARA_SHINJI:
        request->costume = Var_Get(VAR_SHINJI_COSTUME);
        break;
    case CHARA_LEO:
        request->costume = Var_Get(VAR_LEO_COSTUME);
        break;
    default:
        request->costume = -1;
        break;
    }
    if (!request->immediate) {
        if (!CharaPack_HasCharaId(request->secondaryId) && !request->ready) {
            CharaPack_Request(request);
            if (CharaPack_IsRequestComplete(request))
                CharaPackEntry_CreateActor(request);
            else
                request->state = 2;
        } else {
            if (Event_Get())
                CharaPackEntry_CreateActor(request);
            else
                request->state = 2;
        }
    } else {
        CharaPackEntry_CreateActor(request);
    }
    (*(int *)&request->data) = 1;
}
}
