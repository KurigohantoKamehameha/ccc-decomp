#include "game/chara_pack_entry.h"

extern "C" int strcpy(void *, int);

extern "C" void CharaPackEntry_SetAlias(CharaPackInfo *info, int p1)
{
    strcpy(((char *)&info->alias), p1);
    if (!(info->obj == 0)) {
        strcpy(((char *)info->obj + 2448), (int)((char *)&info->alias));
    }
}
