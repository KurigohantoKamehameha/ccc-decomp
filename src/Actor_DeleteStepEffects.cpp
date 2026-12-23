#include "game/actor.h"

extern "C" void Effect_Delete(ActorEffect *);
inline bool Ready(ActorEffect *p) { return p->f0 && p->f4 && p->f8; }
extern "C" void Actor_DeleteStepEffects(Actor *o){ for (int i = 0; i < 8; i++) { if (o->effects[i]) { if (Ready(o->effects[i])) Effect_Delete(o->effects[i]); o->effects[i] = 0; } } }
