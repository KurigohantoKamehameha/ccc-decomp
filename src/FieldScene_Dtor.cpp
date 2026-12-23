#include "game/funcs.h"
#include "game/field_scene.h"
extern "C" char D_08A2D3A0[1];
extern "C" void Script_Dtor(void *, int);
extern "C" void FieldScene_Dtor(struct FieldScene *t, int f){ if (t) { t->vtable = (void *)D_08A2D3A0; Script_Dtor(((char *)t + 0x80), 2); List_Release(t, 0); if (f & 1) Mem_Free(t); } }
