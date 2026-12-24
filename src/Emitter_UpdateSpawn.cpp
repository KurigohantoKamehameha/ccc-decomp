#include "game/emitter.h"
#include "game/emitter_funcs.h"
#include "game/key_anim_funcs.h"

extern "C" {
void Emitter_UpdateSpawn(Emitter *o)
{
    if (KeyAnim_IsConstant((KeyAnim *)&o->rate) && o->rate.count == 0) {
        o->flags &= ~2;
    } else if (o->parentEmitter >= 0) {
        Emitter_SpawnFromParent(o);
    } else {
        Emitter_SpawnParticles(o);
    }
}
}
