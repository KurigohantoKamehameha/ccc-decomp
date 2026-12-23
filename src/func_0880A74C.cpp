extern "C" {
#include "game/save.h"
#include "game/types.h"
#include "game/actor.h"
extern int g_Sound;
void Sound_PlaySeAtPos(int, int, Vec3 *, float, float, float, float);
int Chara_GetKind(Actor *);
void func_0880BF08(int, int, int, Vec3 *);

void func_0880A74C(Actor *actor, unsigned char enabled)
{
    if (!enabled) return;
    if (actor->stateFlags & 0x10000000) return;
    if (actor->id == 20 && !actor->variant) {
        int sound = 49;
        if (actor->stateFlags & 0x800000) sound = 50;
        Sound_PlaySeAtPos(g_Sound, sound, ((Vec3 *)&actor->position), 5.0f, 24.0f, 1.0f, 0.5f);
    } else {
        if ((g_GameState.flags & 0x40) && Chara_GetKind(actor) == 2) return;
        func_0880BF08(actor->flags, 0, actor->groundAttr, ((Vec3 *)&actor->position));
    }
}
}
