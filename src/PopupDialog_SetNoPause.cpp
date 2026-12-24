struct S { char pad[0xF8]; int v; };
extern "C" void PopupDialog_SetNoPause(S* s, int x){ s->v = x; }
