#include "game/effect.h"

struct Slot { int id; Effect *o; float f; int x; Slot() : id(-1), o(0), f(-1.0f), x(-1) {} };
extern "C" Slot g_EffectSlots[36];
extern "C" void *Actor_FindByName(char *); extern "C" void Effect_Delete(Effect *);
extern "C" void EffectSlots_DeleteFirstByActor(char *name){ void *a = Actor_FindByName(name); Slot *s = g_EffectSlots; for (int i = 0; i < 36; i++, s++) { if (s->o && s->o->model == a) { Effect_Delete(s->o); *s = Slot(); break; } } }
