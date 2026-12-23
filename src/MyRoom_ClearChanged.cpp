struct S { char pad[0x5E4]; unsigned char v; };
extern "C" void MyRoom_ClearChanged(S* s){ s->v = 0; }
