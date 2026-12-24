#include "game/chara_id_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif
int CharaId_IsServant(int arg0)
{
    if ((arg0 == 0x11) || (arg0 == 0x12) || (arg0 == 0x13) || (arg0 == 0x14)) {
        return 1;
    }
    return 0;
}

#ifdef __cplusplus
}
#endif
