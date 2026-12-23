struct S { char pad[0x84]; unsigned char v; };
extern "C" void Event_SetSkipSubs(S* s, unsigned char x){ s->v = x; }
