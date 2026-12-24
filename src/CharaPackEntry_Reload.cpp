#include "game/chara_pack_entry.h"

extern "C" int CharaPack_Request();

extern "C" int CharaPackEntry_Reload(CharaPackInfo *info)
{
    int result = CharaPack_Request();
    info->state = 2;
    return result;
}
