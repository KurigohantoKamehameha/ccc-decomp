extern "C" {
#include "game/save.h"
#include "game/types.h"
#include "game/actor_funcs.h"
#include "game/game_flags.h"
#include "game/chara_funcs.h"
#include "game/footstep_funcs.h"
#include "game/sound_funcs.h"
#include "game/sound_globals.h"
#include "game/chara_ids.h"

void Actor_PlayFootstep(Actor *actor, int stepped)
{
    if (!(unsigned char)stepped)
        return;
    if (actor->stateFlags & ACTOR_STATE_SILENT_STEPS)
        return;
    if (actor->id == CHARA_GILGAMESH && !actor->variant) {
        int sound = 49;
        if (actor->stateFlags & ACTOR_STATE_SECOND_FOOT_RAISED)
            sound = 50;
        Sound_PlaySeAtPos((int)g_Sound, sound, (Vec3 *)&actor->position, 5.0f, 24.0f, 1.0f, 0.5f);
    } else {
        if ((g_GameState.flags & GAME_DUNGEON) && Chara_GetKind(actor) == 2)
            return;
        Footstep_PlaySe((void *)actor->flags, 0, actor->groundAttr, (const Vec3WA *)((Vec3 *)&actor->position));
    }
}
}
