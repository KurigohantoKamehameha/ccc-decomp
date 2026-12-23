struct S { char pad[0x1BCC]; int v; };
extern "C" void Actor_SetScriptEntry(S* s, int x){ s->v = x; }
