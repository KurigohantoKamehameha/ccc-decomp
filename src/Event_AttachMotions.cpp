struct S { char pad[0x1C0]; void* v; };
extern "C" void EventRes_AttachMotions(void*);
extern "C" void Event_AttachMotions(S* s){ EventRes_AttachMotions(s->v); }
