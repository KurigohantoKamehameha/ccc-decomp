struct S { char pad[0x204]; int v; };
extern "C" int CharaAssets_GetPartnerId(S* s){ return s->v; }
