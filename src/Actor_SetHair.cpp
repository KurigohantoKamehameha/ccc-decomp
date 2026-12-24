#include "game/actor_funcs.h"

extern "C" {
extern char s_hair_aShape[1];
extern char s_hair_bShape[1];
extern char s_hair_cShape[1];

void Model_ShowMesh(Model *, char *, int);

void Actor_SetHair(Actor *actor, unsigned int index, int show)
{
    char *names[3] = {s_hair_aShape, s_hair_bShape, s_hair_cShape};
    if (index < 3)
        Model_ShowMesh(&actor->model, names[index], (show != 0) & 0xFF);
}
}
