#include "game/chara_id_funcs.h"

int CharaId_IsServantModel(int p0)
{
    if ((p0 < 17) != 0) {
        return 0;
    }
    if ((p0 < 47) == 0) {
        return 0;
    }
    return 1;
}
