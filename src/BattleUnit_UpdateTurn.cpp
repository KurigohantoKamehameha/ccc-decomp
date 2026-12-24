#include "game/battle_unit.h"
struct BattleUnitView : BattleUnit {
    void Get(Vec3WA *r) const { r->x = position.x; r->y = position.y; r->z = position.z; }
    void Get2(Vec3WA &r) const { r.x = position.x; r.y = position.y; r.z = position.z; }
};

extern "C" {




}
extern "C" {
int BattleUnit_GetTurnTargetPos(BattleUnitView *, int, Vec3WA *);
void Vfpu_Vec3Sub(Vec3WA *, const Vec3WA *, const Vec3WA *);
void Vec3_NormalizeXZ(const Vec3WA *, Vec3WA *);
float Vec3_GetYaw(const Vec3WA *);

void BattleUnit_UpdateTurn(BattleUnitView *state)
{
    if (state->fCC == 0 || state->fCC == 1) {
        Vec3WA target;
        target.x = 0.0f;
        target.y = 0.0f;
        target.z = 0.0f;
        if (BattleUnit_GetTurnTargetPos(state, state->fC8, &target)) {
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
        if (!state->fCC)
            state->fC8 = 0;
    } else {
        state->rotation.y += state->fE0;
        if (--state->moveLength <= 0) {
            if (state->fCC == 2) {
                state->fCC = 0;
                state->fC8 = 0;
            } else if (state->fCC == 3) {
                state->fCC = 1;
            }
        }
    }
}
}
