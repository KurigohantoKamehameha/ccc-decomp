#include "game/chara_pack_entry.h"
#include "game/chara_pack_entry_funcs.h"
#include "game/libc_funcs.h"

void CharaPackEntry_SetAlias(CharaPackInfo *info, int p1)
{
    strcpy(((char *)&info->alias), (const char *)p1);
    if (!(info->obj == 0)) {
        strcpy(((char *)info->obj + 2448), (const char *)(int)((char *)&info->alias));
    }
}
