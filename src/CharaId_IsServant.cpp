#include "game/chara_id_funcs.h"
#include "game/chara_ids.h"

#ifdef __cplusplus
extern "C" {
#endif
int CharaId_IsServant(int arg0)
{
    if ((arg0 == CHARA_SABER) || (arg0 == CHARA_ARCHER) || (arg0 == CHARA_CASTER) || (arg0 == CHARA_GILGAMESH)) {
        return 1;
    }
    return 0;
}

#ifdef __cplusplus
}
#endif
