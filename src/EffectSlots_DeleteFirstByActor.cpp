struct T { char p[0xF0]; void *fF0; };
struct Slot { int id; T *o; float f; int x; Slot() : id(-1), o(0), f(-1.0f), x(-1) {} };
extern "C" Slot D_08B6CB00[36];
extern "C" void *Actor_FindByName(char *); extern "C" void Effect_Delete(T *);
extern "C" void EffectSlots_DeleteFirstByActor(char *name){ void *a = Actor_FindByName(name); Slot *s = D_08B6CB00; for (int i = 0; i < 36; i++, s++) { if (s->o && s->o->fF0 == a) { Effect_Delete(s->o); *s = Slot(); break; } } }
