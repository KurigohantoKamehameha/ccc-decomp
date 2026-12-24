#include "game/actor_funcs.h"
#include "game/save.h"
#include "game/chara_funcs.h"
#include "game/player_funcs.h"
#include "game/var_funcs.h"
#include "game/player_globals.h"
#include "game/story_vars.h"

extern "C" {

void Player_LoadModel(int model)
{
    Save *save = &g_Save;
    int id = save->playerId;
    if (id != -1) {
        Actor *actor = Chara_LoadModel(0, 0, id, -1, -1, 1, 0, save->servantLevel, 0, model, 1, 0, 0, 0, 0);
        if (actor) {
            Actor *other;
            Actor_SetPosVec(actor, ((char *)&g_SavedPlayerPos));
            Actor_SetRotY(actor, g_SavedPlayerYaw);
            other = Actor_FindByKind(1);
            if (other) {
                other->leader = actor;
                actor->partner = other;
            }
        }
    }
    save->playerOutfit = model;
    Var_Set(VAR_PLAYER_OUTFIT, model);
}
}
