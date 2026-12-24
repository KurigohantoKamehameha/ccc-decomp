#include "game/chara_id_funcs.h"

int CharaId_IsEnemy(int p0)
{
    if (p0 == 0x19) {
        return 1;
    }
    if ((p0 < 57) != 0) {
        return 0;
    }
    if ((p0 < 152) == 0) {
        return 0;
    }
    return 1;
}
