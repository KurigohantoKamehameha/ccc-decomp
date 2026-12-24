struct S { char pad[0x120]; unsigned char v; };
extern "C" void PopupDialog_SetHideFrame(S* s, unsigned char x){ s->v = x; }
