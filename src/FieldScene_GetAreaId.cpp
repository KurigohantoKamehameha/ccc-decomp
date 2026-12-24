struct S { char pad[0x50]; int areaId; };
extern "C" int FieldScene_GetAreaId(S* s){ return s->areaId; }
