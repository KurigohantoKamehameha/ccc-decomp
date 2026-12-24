#include "game/chara_pack_funcs.h"
#include "game/pak_funcs.h"

int CharaPack_IsRequestComplete(CharaPackInfo *charaPackInfo)
{
    if (!Pak_PendingCount())
        return 1;
    return 0;
}
