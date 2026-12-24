#include "game/battle_camera_funcs.h"
#include "game/chara_funcs.h"
#include "game/chara_ids.h"

extern "C" {
typedef struct O {
    char pad[0x18];
    int kind;
} O;

int BattleCamera_GetMoveRow(BattleUnit *battleUnit, BattleUnit *battleUnit2)
{
    int r = 2;
    if (Chara_GetKind((Actor *)(*((int *)battleUnit2))) == 1)
        r = 0;
    {
        int v = r;
        if ((O *)battleUnit) {
            if (((O *)battleUnit)->kind == CHARA_ARCHER || ((O *)battleUnit)->kind == CHARA_GILGAMESH)
                v = r + 1;
        }
        return v;
    }
}
}
