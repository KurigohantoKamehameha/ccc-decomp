#include "game/chara_pack_entry.h"

extern "C" int Mem_Free(CharaPackInfo *, int);

extern "C" void CharaPackEntry_Dtor(CharaPackInfo *info, int p1)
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
    Mem_Free(info, (p1 & 1));
}
