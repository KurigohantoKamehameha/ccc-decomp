#include "game/chara_pack_entry.h"
#include "game/chara_pack_entry_funcs.h"
#include "game/libc_funcs.h"

CharaPackInfo *CharaPackEntry_Ctor(CharaPackInfo *info)
{
    int invalid = -1;
    info->data = 0;
    info->obj = 0;
    info->role = invalid;
    info->position.x = 0;
    info->position.y = 0;
    info->position.z = 0;
    info->state = 0;
    info->side = invalid;
    info->id = invalid;
    info->secondaryId = invalid;
    info->linkId = invalid;
    info->paramIndex = invalid;
    info->costume = invalid;
    info->variant = 1;
    info->level = invalid;
    info->spawn = invalid;
    info->f98 = invalid;
    info->battleEnemyId = invalid;
    info->scriptMarker = invalid;
    info->params = 0;
    info->player = 0;
    info->quiet = 0;
    info->force = 0;
    info->ready = 0;
    info->positionDirty = 0;
    info->rotationDirty = 0;
    info->immediate = 0;
    info->fAF = 0;
    info->altData = 0;
    info->async = 0;
    memset(info->name, 0, 32);
    memset(info->alias, 0, 32);
    return info;
}
