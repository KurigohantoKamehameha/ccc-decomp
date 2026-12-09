typedef struct {
    float x, y, z;
    int w;
} ActorVector;

typedef struct ActorState {
    char pad00[0xA0];
    ActorVector vectorA0, vectorB0;
    char padC0[0x120];
    ActorVector inputPosition, inputVector;
    char pad200[0x28];
    int mode;
    char pad22C[0x15];
    unsigned char active;
} ActorState;

extern void func_0881078C(ActorState *, ActorVector *, ActorVector *);

void func_08810C50(ActorState *state, int mode, const ActorVector *position,
                   const ActorVector *vector)
{
    state->mode = mode;
    state->inputPosition = *position;
    state->inputVector = *vector;
    state->active = 1;
    func_0881078C(state, &state->vectorA0, &state->vectorB0);
}
