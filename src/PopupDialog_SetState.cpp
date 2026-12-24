struct S { char pad[0x100]; int v; };
extern "C" void PopupDialog_SetState(S* s, int x){ s->v = x; }
