#include "game/layout.h"
#include "game/info_mat_pop.h"
extern "C" char InfoMatPop_vtable[1];
extern "C" void FileBuf_Dtor(void *, int);
extern "C" void Layout_Delete(void *, int);
extern "C" void List_Release(void *, int);
extern "C" void __vec_delete(void *, int, int, void *, int, int);
extern "C" void InfoMatPopState_Dtor(void *, int);
extern "C" void Surface_Dtor(void);
extern "C" void Mem_Free(void *);
extern "C" void InfoMatPop_Dtor(struct InfoMatPop *t, int f){ if (t) { t->vtable = (void *)InfoMatPop_vtable; FileBuf_Dtor(((char *)t + 0x208), 2); InfoMatPopState_Dtor(((char *)t + 0x1F0), 2); __vec_delete(((char *)t + 0xB0), 4, 0x50, Surface_Dtor, 0, 0); Layout_Delete(((char *)t + 0x50), 2); List_Release(t, 0); if (f & 1) Mem_Free(t); } }
