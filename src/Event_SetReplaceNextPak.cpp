struct S { char pad[0xDC]; unsigned char replaceNextPak; };
extern "C" void Event_SetReplaceNextPak(S* s){ s->replaceNextPak = 1; }
