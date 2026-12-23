struct S { char pad[0x1C0]; void* v; };
extern "C" void EventRes_DisableActors(void*);
extern "C" void Event_DisableActors(S* s){ EventRes_DisableActors(s->v); }
