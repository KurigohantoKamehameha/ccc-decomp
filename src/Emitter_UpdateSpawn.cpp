#include "game/emitter.h"

extern "C" {
int KeyAnim_IsConstant(void *);
void Emitter_SpawnFromParent(struct Emitter *);
void Emitter_SpawnParticles(struct Emitter *);

void Emitter_UpdateSpawn(struct Emitter *o)
{
    if (KeyAnim_IsConstant(((char *)&o->rate)) && o->rate.count == 0) {
        o->flags &= ~2;
    } else if (o->parentEmitter >= 0) {
        Emitter_SpawnFromParent(o);
    } else {
        Emitter_SpawnParticles(o);
    }
}
}
