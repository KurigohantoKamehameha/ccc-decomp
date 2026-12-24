#include "game/chara_id_funcs.h"

int CharaId_IsNpc(int p0)
{
    if (p0 == 0xD0) {
        return 1;
    }
    if (p0 == 0xD1) {
        return 1;
    }
    if ((p0 < 152) != 0) {
        return 0;
    }
    if ((p0 < 211) == 0) {
        return 0;
    }
    return 1;
}
