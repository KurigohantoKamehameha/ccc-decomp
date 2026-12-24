#include "game/battle.h"
#include "game/battle_funcs.h"
#include "game/chara_ids.h"

static inline int IsFoeKind(int kind)
{
    if (kind == 0 || kind == 1) {
        return 1;
    }
    return 0;
}

static inline int IsPlayerKind(int kind)
{
    if (kind == CHARA_SABER || kind == CHARA_ARCHER || kind == CHARA_CASTER || kind == CHARA_GILGAMESH || kind == CHARA_ELIZABETH_PARTNER) {
        return 1;
    }
    return 0;
}

int Battle_IsMainPair(Battle *battle)
{
    if (battle->outcome != 0) {
        return 0;
    }
    if (battle->resultFlags & 2) {
        return 0;
    }

    BattleUnit **units = battle->units;
    BattleUnit *foe = units[2];
    BattleUnit *player = units[0];
    if (!foe || !player) {
        return 0;
    }

    int foeKind = foe->kind;
    int playerKind = player->kind;
    if (IsFoeKind(foeKind) && IsPlayerKind(playerKind)) {
        return 1;
    }
    return 0;
}
