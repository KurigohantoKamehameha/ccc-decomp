#include "game/enemy_id_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif
int EnemyId_IsGroup6FMember(int arg0)
{
    if ((arg0 == 0x6B) || (arg0 == 0x6C) || (arg0 == 0x6D) || (arg0 == 0x6E)) {
        return 1;
    }
    return 0;
}

#ifdef __cplusplus
}
#endif
