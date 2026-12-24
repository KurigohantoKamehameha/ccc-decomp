#include "game/battle_unit.h"
#include "game/vfpu_funcs.h"
#include "game/battle_unit_funcs.h"

struct BattleUnitView : BattleUnit {
    void Get(Vec3WA *r) const
    {
        r->x = position.x;
        r->y = position.y;
        r->z = position.z;
    }

    void Get2(Vec3WA &r) const
    {
        r.x = position.x;
        r.y = position.y;
        r.z = position.z;
    }
};

extern "C" {
void Vec3_NormalizeXZ(const Vec3WA *, Vec3WA *);
float Vec3_GetYaw(const Vec3WA *);

void BattleUnit_UpdateTurn(BattleUnitView *state)
{
    if (state->turnMode == 0 || state->turnMode == 1) {
        Vec3WA target;
        target.x = 0.0f;
        target.y = 0.0f;
        target.z = 0.0f;
        if (BattleUnit_GetTurnTargetPos(state, state->turnTarget, &target)) {
            Vec3WA direction, delta;
            Vec3WA origin, difference;
            Vec3WA *input = &origin;
            state->Get(&origin);
            Vfpu_Vec3Sub(&difference, &target, input);
            delta.x = difference.x;
            delta.y = difference.y;
            delta.z = difference.z;
            Vec3_NormalizeXZ(&delta, &direction);
            state->rotation.y = Vec3_GetYaw(&direction);
        }
        if (!state->turnMode)
            state->turnTarget = 0;
    } else {
        state->rotation.y += state->turnStep;
        if (--state->moveLength <= 0) {
            if (state->turnMode == 2) {
                state->turnMode = 0;
                state->turnTarget = 0;
            } else if (state->turnMode == 3) {
                state->turnMode = 1;
            }
        }
    }
}
}
