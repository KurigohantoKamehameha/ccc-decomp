#include "game/vec.h"

typedef struct ActorState {
    char pad00[0xA0];
    Vec3W vectorA0, vectorB0;
    char padC0[0x120];
    Vec3W inputPosition, inputVector;
    char pad200[0x20];
    int mode;
} ActorState;

extern void LookAt_RefreshTarget(ActorState *, Vec3W *, Vec3W *);

void LookAt_StartMode(ActorState *state, int mode, const Vec3W *position,
                   const Vec3W *vector)
{
    state->mode = mode;
    state->inputPosition = *position;
    state->inputVector = *vector;
    LookAt_RefreshTarget(state, &state->vectorA0, &state->vectorB0);
}
