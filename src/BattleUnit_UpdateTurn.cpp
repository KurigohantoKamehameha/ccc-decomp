extern "C" {
struct __attribute__((aligned(16))) Position {
    float x, y, z;
    Position() {}
    Position(const Position &p) : x(p.x), y(p.y), z(p.z) {}
};

struct TurnState {
    char pad00[0x30];
    Position position;
    float f40, angle;
    char pad48[0xC4 - 0x48];
    int frames, target, mode;
    char padD0[0x10];
    float step;
    void Get(Position *r) const { r->x = position.x; r->y = position.y; r->z = position.z; }
    void Get2(Position &r) const { r.x = position.x; r.y = position.y; r.z = position.z; }
};

}
extern "C" {
int BattleUnit_GetTurnTargetPos(TurnState *, int, Position *);
void Vfpu_Vec3Sub(Position *, const Position *, const Position *);
void Vec3_NormalizeXZ(const Position *, Position *);
float Vec3_GetYaw(const Position *);

void BattleUnit_UpdateTurn(TurnState *state)
{
    if (state->mode == 0 || state->mode == 1) {
        Position target;
        target.x = 0.0f;
        target.y = 0.0f;
        target.z = 0.0f;
        if (BattleUnit_GetTurnTargetPos(state, state->target, &target)) {
            Position direction, delta;
            Position origin, difference;
            Position *input = &origin;
            state->Get(&origin);
            Vfpu_Vec3Sub(&difference, &target, input);
            delta.x = difference.x;
            delta.y = difference.y;
            delta.z = difference.z;
            Vec3_NormalizeXZ(&delta, &direction);
            state->angle = Vec3_GetYaw(&direction);
        }
        if (!state->mode)
            state->target = 0;
    } else {
        state->angle += state->step;
        if (--state->frames <= 0) {
            if (state->mode == 2) {
                state->mode = 0;
                state->target = 0;
            } else if (state->mode == 3) {
                state->mode = 1;
            }
        }
    }
}
}
