#include "game/funcs.h"
struct T { char p0[0x7C]; void *f7C; };
extern "C" char FieldMap_vtable[1];
extern "C" void FieldMap_DeleteModels(void *);
extern "C" void func_0895BD80(void *, int);
extern "C" void FieldMap_Dtor(struct T *t, int f){ if (t) { t->f7C = (void *)FieldMap_vtable; FieldMap_DeleteModels(t); func_0895BD80(((char *)t + 0xC), 2); if (f & 1) Mem_Free(t); } }
