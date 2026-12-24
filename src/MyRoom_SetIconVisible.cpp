struct S { char pad[0x5E9]; unsigned char iconVisible; };
extern "C" void MyRoom_SetIconVisible(S* s, unsigned char x){ s->iconVisible = x; }
