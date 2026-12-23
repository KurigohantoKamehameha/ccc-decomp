struct S { char pad[0xC4]; unsigned char v; };
extern "C" unsigned char DungeonNext_IsShown(S* s){ return s->v; }
