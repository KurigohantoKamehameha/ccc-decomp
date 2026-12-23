struct S { char pad[0x100]; int v; };
extern "C" int SgPack_GetImageId(S* s){ return s->v; }
