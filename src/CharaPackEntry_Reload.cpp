#include "game/chara_pack_entry.h"

extern "C" int CharaPack_Request();
extern "C" int CharaPackEntry_Reload(CharaPackInfo* p0){ int r0 = CharaPack_Request(); p0->state = 0x2; return r0; }
