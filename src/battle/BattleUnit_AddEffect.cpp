#include "game/battle_unit_funcs.h"
#include "game/battle.h"
#include "game/rng.h"
#include "game/flag_funcs.h"
#include "game/chara_id_funcs.h"
#include "game/libc_funcs.h"
#include "game/battle_funcs.h"
#include "game/chara_funcs.h"

inline bool HasAt(EffectGroup *group, int j)
{
    int w, k;
    Flag_Split(j, &w, &k);
    return (group->flags[w] & (1 << k)) != 0;
}

extern "C" bool BattleUnit_AddEffect(BattleUnit *unit, int op, int a, int slot, int b, int c, int threshold, int e)
{
    if (op <= 0 && op >= 0x3A)
        return false;
    if (!Chara_GetKind(unit->actor))
        return false;
    switch (op) {
    case 0x34:
        unit->SetAilment(0x40, b, c, threshold, e);
        if (unit->side == 0) {
            Battle *t = Battle_Get();
            if (t)
                Battle_RollExtraSkills(t, threshold);
        }
        break;
    case 0x1:
        unit->SetAilment(1, b, c, threshold, e);
        break;
    case 0x2:
        unit->SetAilment(2, b, c, threshold, e);
        break;
    case 0x2F:
        unit->SetAilment(32, b, c, threshold, e);
        break;
    case 0x3:
        unit->SetAilment(4, b, c, threshold, e);
        break;
    case 0x4:
        unit->SetAilment(8, b, c, threshold, e);
        if (unit->side == 0 || unit->side == 1) {
            Battle *t = Battle_Get();
            if (t) {
                int n = unit->side;
                Rng r;
                for (int i = 0; i < 6; i++)
                    t->side[n].paralyzed[i] = r.Next() % 100 <= threshold;
            }
        }
        break;
    case 0x2E:
        unit->SetAilment(0x10, b, c, threshold, e);
        break;
    case 0x5:
        unit->SetStatus(0, b, c);
        break;
    case 0x6:
        unit->SetStatus(1, b, c);
        break;
    case 0x7:
        unit->SetStatus(2, b, c);
        break;
    case 0x8:
        unit->SetStatus(3, b, c);
        break;
    case 0x9: {
        unit->stunTurns = c;
        BattleUnit_DeleteEffects(unit, 4);
        int k = 0x206A000;
        if (CharaId_GetBase(unit->kind) == 0x61)
            k = 0x206A00A;
        BattleUnit_CreateEffect(unit, k, 0, -1, 1, 4);
    } break;
    case 0xA:
        Chara_SetHp(unit->actor, 0);
        break;
    case 0xB:
        if (slot == 0 && HasAt(unit->effects, 5))
            unit->ClearEffect(0, 5);
        else
            unit->SetEffect(slot, 0, a, b, c, threshold);
        break;
    case 0xC:
        if (slot == 0 && HasAt(unit->effects, 5))
            unit->ClearEffect(0, 5);
        else
            unit->SetEffect(slot, 1, a, b, c, threshold);
        break;
    case 0xD:
        if (slot == 0 && HasAt(unit->effects, 6))
            unit->ClearEffect(0, 6);
        else
            unit->SetEffect(slot, 2, a, b, c, threshold);
        break;
    case 0xE:
        if (slot == 0 && HasAt(unit->effects, 7))
            unit->ClearEffect(0, 7);
        else
            unit->SetEffect(slot, 3, a, b, c, threshold);
        break;
    case 0xF:
        if (slot == 0 && HasAt(unit->effects, 8))
            unit->ClearEffect(0, 8);
        else
            unit->SetEffect(slot, 4, a, b, c, threshold);
        break;
    case 0x14:
        unit->SetEffect(slot, 9, a, b, c, threshold);
        break;
    case 0x15:
        if (slot == 0 && HasAt(unit->effects, 11))
            unit->ClearEffect(0, 11);
        else
            unit->SetEffect(slot, 10, a, b, c, threshold);
        break;
    case 0x17:
        unit->SetEffect(slot, 12, a, b, c, threshold);
        break;
    case 0x18:
        unit->SetEffect(slot, 13, a, b, c, threshold);
        break;
    case 0x19:
        unit->SetEffect(slot, 14, a, b, c, threshold);
        break;
    case 0x1A:
        unit->SetEffect(slot, 15, a, b, c, threshold);
        break;
    case 0x1B:
        unit->SetEffect(slot, 16, a, b, c, threshold);
        break;
    case 0x27:
        unit->SetEffect(slot, 17, a, b, c, threshold);
        break;
    case 0x1C:
        if (slot == 0 && HasAt(unit->effects, 5))
            unit->ClearEffect(0, 5);
        else
            unit->SetEffect(slot, 0, a, b, c, threshold);
        if (slot == 0 && HasAt(unit->effects, 6))
            unit->ClearEffect(0, 6);
        else
            unit->SetEffect(slot, 2, a, b, c, threshold);
        unit->SetEffect(slot, 20, a, b, c, threshold);
        break;
    case 0x1D:
        unit->SetEffect(slot, 19, a, b, c, threshold);
        break;
    case 0x1E:
        unit->SetEffect(slot, 20, a, b, c, threshold);
        break;
    case 0x1F:
        unit->SetEffect(slot, 21, a, b, c, threshold);
        break;
    case 0x20:
        unit->SetEffect(slot, 22, a, b, c, threshold);
        break;
    case 0x21:
        unit->SetEffect(slot, 23, a, b, c, threshold);
        break;
    case 0x22:
        unit->SetEffect(slot, 24, a, b, c, threshold);
        break;
    case 0x23:
        unit->SetEffect(slot, 25, a, b, c, threshold);
        break;
    case 0x24:
        unit->SetEffect(slot, 26, a, b, c, threshold);
        break;
    case 0x25:
        unit->SetEffect(slot, 27, a, b, c, threshold);
        break;
    case 0x26:
        unit->SetEffect(slot, 28, a, b, c, threshold);
        break;
    case 0x31:
        unit->SetEffect(slot, 30, a, b, c, threshold);
        break;
    case 0x33:
        unit->SetEffect(slot, 31, a, b, c, threshold);
        break;
    case 0x35:
        unit->SetEffect(slot, 32, a, b, c, threshold);
        break;
    case 0x38:
        unit->SetEffect(slot, 33, a, b, c, threshold);
        break;
    case 0x32:
        unit->SetEffect(slot, 34, a, b, c, threshold);
        break;
    case 0x10:
        if (slot == 0 && HasAt(unit->effects, 0))
            unit->ClearEffect(0, 0);
        else if (slot == 0 && HasAt(unit->effects, 1))
            unit->ClearEffect(0, 1);
        else
            unit->SetEffect(slot, 5, a, b, c, threshold);
        break;
    case 0x11:
        if (slot == 0 && HasAt(unit->effects, 2))
            unit->ClearEffect(0, 2);
        else
            unit->SetEffect(slot, 6, a, b, c, threshold);
        break;
    case 0x12:
        if (slot == 0 && HasAt(unit->effects, 3))
            unit->ClearEffect(0, 3);
        else
            unit->SetEffect(slot, 7, a, b, c, threshold);
        break;
    case 0x13:
        if (slot == 0 && HasAt(unit->effects, 4))
            unit->ClearEffect(0, 4);
        else
            unit->SetEffect(slot, 8, a, b, c, threshold);
        break;
    case 0x16:
        if (slot == 0 && HasAt(unit->effects, 10))
            unit->ClearEffect(0, 10);
        else
            unit->SetEffect(slot, 11, a, b, c, threshold);
        break;
    }
    return true;
}
