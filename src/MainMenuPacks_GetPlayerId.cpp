struct S { char pad[0x200]; int v; };
extern "C" int MainMenuPacks_GetPlayerId(S* s){ return s->v; }
