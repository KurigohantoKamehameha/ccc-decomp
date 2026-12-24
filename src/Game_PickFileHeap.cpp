#include "game/save.h"
#include "game/game_funcs.h"
#include "game/str_funcs.h"
#include "game/chara_ids.h"
#ifdef __cplusplus
extern "C" {
#endif
extern char D_08A29678[1], D_08A29688[1], D_08A29698[1], D_08A296AC[1], D_08A296C0[1], D_08A296D4[1];

static inline int HasFlag(void *v, const char *s, unsigned char n)
{
    return Str_InList((const char *)v, (const char **)s, n);
}

int Game_PickFileHeap(void *v)
{
    switch (g_Save.playerId) {
    case 0:
        if (HasFlag(v, D_08A29678, 4))
            return 4;
        break;
    case 1:
        if (HasFlag(v, D_08A29688, 4))
            return 4;
        break;
    }
    switch (g_Save.servantId) {
    case CHARA_SABER:
        if (HasFlag(v, D_08A29698, 5))
            return 5;
        break;
    case CHARA_ARCHER:
        if (HasFlag(v, D_08A296AC, 5))
            return 5;
        break;
    case CHARA_CASTER:
        if (HasFlag(v, D_08A296C0, 5))
            return 5;
        break;
    case CHARA_GILGAMESH:
        if (HasFlag(v, D_08A296D4, 4))
            return 5;
        break;
    }
    return 3;
}
#ifdef __cplusplus
}
#endif
