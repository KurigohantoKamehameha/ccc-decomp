extern "C" {
#include "game/save.h"
#include "game/types.h"
#include "game/actor_funcs.h"
#include "game/game_flags.h"
extern int g_Sound;
void Sound_PlaySeAtPos(int, int, Vec3 *, float, float, float, float);
int Chara_GetKind(Actor *);
void Footstep_PlaySe(int, int, int, Vec3 *);

void Actor_PlayFootstep(Actor *actor, int stepped)
{
    if (!(unsigned char)stepped)
        return;
    if (actor->stateFlags & ACTOR_STATE_SILENT_STEPS)
        return;
    if (actor->id == 20 && !actor->variant) {
        int sound = 49;
        if (actor->stateFlags & ACTOR_STATE_SECOND_FOOT_RAISED)
            sound = 50;
        Sound_PlaySeAtPos(g_Sound, sound, (Vec3 *)&actor->position, 5.0f, 24.0f, 1.0f, 0.5f);
    } else {
        if ((g_GameState.flags & GAME_DUNGEON) && Chara_GetKind(actor) == 2)
            return;
        Footstep_PlaySe(actor->flags, 0, actor->groundAttr, (Vec3 *)&actor->position);
    }
}
}
