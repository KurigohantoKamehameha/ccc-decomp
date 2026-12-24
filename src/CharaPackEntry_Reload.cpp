#include "game/chara_pack_entry.h"
#include "game/chara_pack_entry_funcs.h"

extern "C" int CharaPack_Request();

int CharaPackEntry_Reload(CharaPackInfo *info)
{
    int result = CharaPack_Request();
    info->state = 2;
    return result;
}
