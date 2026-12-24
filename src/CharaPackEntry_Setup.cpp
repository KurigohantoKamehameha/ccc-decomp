#include "game/save.h"
#include "game/funcs.h"
#include "game/chara_pack_entry.h"

extern "C" {
extern int CharaPack_HasCharaId(int);
extern void CharaPack_Request(CharaPackInfo *);
extern int CharaPack_IsRequestComplete(CharaPackInfo *);
extern void CharaPackEntry_CreateActor(CharaPackInfo *);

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
    case 152:
        request->costume = Var_Get(13);
        break;
    case 0:
    case 1:
        g_Save.playerOutfit = Var_Get(18);
        request->costume = g_Save.playerOutfit;
        break;
    case 17:
    case 18:
    case 19:
    case 20:
        g_Save.servantCostume = Var_Get(19);
        if (request->secondaryId == 20)
            g_Save.servantCostume = g_Save.servantCostume == 1 ? 0 : g_Save.servantCostume;
        g_Save.chosenServantCostume = g_Save.servantCostume;
        request->costume = g_Save.servantCostume;
        break;
    case 2:
        request->costume = Var_Get(14);
        break;
    case 3:
        request->costume = Var_Get(15);
        break;
    case 4:
        request->costume = Var_Get(16);
        break;
    case 11:
        request->costume = Var_Get(17);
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
