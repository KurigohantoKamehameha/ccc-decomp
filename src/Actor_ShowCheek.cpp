#include "game/actor_funcs.h"
#include "game/model_funcs.h"

extern "C" {
extern const char s_cheekShape[1];
}

void Actor_ShowCheek(Actor *actor, int show)
{
    Model_ShowMesh(&actor->model, s_cheekShape, (show != 0) & 0xFF);
}
