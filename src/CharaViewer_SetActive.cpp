struct S { char pad[0x74]; unsigned char v; };
extern "C" void CharaViewer_SetActive(S* s, unsigned char x){ s->v = x; }
