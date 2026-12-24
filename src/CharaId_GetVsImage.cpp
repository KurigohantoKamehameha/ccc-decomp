#include "game/chara_id_funcs.h"
#include "game/chara_ids.h"

extern "C" {
void CharaId_GetVsImage(int kind, int *out)
{
    switch (kind) {
    case CHARA_SABER:
        *out = 0x1F80012;
        break;
    case CHARA_ARCHER:
        *out = 0x1F8000C;
        break;
    case CHARA_CASTER:
        *out = 0x1F8000F;
        break;
    case CHARA_GILGAMESH:
        *out = 0x1F8001E;
        break;
    case CHARA_ELIZABETH_PARTNER:
        *out = 0x1F8001C;
        break;
    case CHARA_GAWAIN:
        *out = 0x1F80012;
        break;
    default:
        *out = -1;
        break;
    }
}
}
