#include "game/chara_pack_entry.h"

extern "C" {
extern void *Chara_LoadModel(int, int, int, int, int, int, int, int, int, int, int, int, int, int, int);
extern void CharaPackEntry_SetupMaster(CharaPackInfo *);
extern void CharaPackEntry_SetupServant(CharaPackInfo *);
extern void CharaPackEntry_SetupNpc(CharaPackInfo *);

void CharaPackEntry_CreateActor(CharaPackInfo *info)
{
    info->obj = Chara_LoadModel(info->side, info->id, info->secondaryId, info->linkId, info->paramIndex, info->player,
        info->params, info->level, info->f98, info->costume, info->variant, info->quiet, info->force, info->altData,
        info->async);
    switch (info->role) {
    case 0:
    case 2:
        if (info->obj)
            CharaPackEntry_SetupMaster(info);
        break;
    case 1:
    case 3:
        if (info->obj)
            CharaPackEntry_SetupServant(info);
        break;
    case 4:
        if (info->obj)
            CharaPackEntry_SetupNpc(info);
        break;
    }
    info->ready = 1;
    info->state = 3;
}
}
