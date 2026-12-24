#include "game/field_map.h"

extern "C" char FieldModelSlot_Dtor[];
extern "C" int FieldMap_Release();
extern "C" int __vec_delete(int, int, int, void*, int, int);
extern "C" void FieldMap_DeleteModels(FieldMap* p0){ FieldMap_Release(); if ((*(int *)&p0->models) == 0) { return; } __vec_delete((*(int *)&p0->models), -1, 0x6C0, (&FieldModelSlot_Dtor), 0x1, 0); (*(int *)&p0->models) = 0; return; }
