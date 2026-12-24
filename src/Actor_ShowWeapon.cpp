#include "game/actor_funcs.h"

extern "C" {
extern char s_weapon_00Shape[1];
extern char s_weapon_01Shape[1];
extern char s_weapon_02Shape[1];
extern char s_weapon_03Shape[1];
extern char s_weapon_04Shape[1];
extern char s_weapon_05Shape[1];
extern char s_weapon_06Shape[1];

void Model_ShowMesh(Model *, char *, int);

void Actor_ShowWeapon(Actor *actor, unsigned int index, int show)
{
    char *names[7] = {s_weapon_00Shape, s_weapon_01Shape, s_weapon_02Shape, s_weapon_03Shape, s_weapon_04Shape,
        s_weapon_05Shape, s_weapon_06Shape};
    if (index < 7)
        Model_ShowMesh(&actor->model, names[index], (show != 0) & 0xFF);
}
}
