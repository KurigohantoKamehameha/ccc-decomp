#include "game/chara_pack_entry.h"
#include "game/chara_pack_entry_funcs.h"
#include "game/mem_funcs.h"

void CharaPackEntry_Dtor(CharaPackInfo *info, int p1)
{
    if (info == 0) {
        return;
    }
    info->ready = 0;
    info->positionDirty = 0;
    info->rotationDirty = 0;
    if ((p1 & 1) == 0) {
        return;
    }
    Mem_Free(info);
}
