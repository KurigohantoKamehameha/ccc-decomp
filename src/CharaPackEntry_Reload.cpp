#include "game/chara_pack_entry.h"
#include "game/chara_pack_entry_funcs.h"

extern "C" int CharaPack_Request();

void CharaPackEntry_Reload(CharaPackInfo *info)
{
    CharaPack_Request();
    info->state = 2;
}
