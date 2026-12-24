#include "game/layout.h"

struct T { char p0[0x44]; void *f44; };
extern "C" char Osioki_vtable[1];
extern "C" void FileBuf_Dtor(void *, int);
extern "C" void Layout_Delete(void *, int);
extern "C" void List_Release(void *, int);
extern "C" void OsiokiState_Dtor(void *, int);
extern "C" void Mem_Free(void *);
extern "C" void Osioki_Dtor(struct T *t, int f){ if (t) { t->f44 = (void *)Osioki_vtable; OsiokiState_Dtor(((char *)t + 0x2FC), 2); FileBuf_Dtor(((char *)t + 0x2F0), 2); Layout_Delete(((char *)t + 0x290), 2); Layout_Delete(((char *)t + 0x230), 2); Layout_Delete(((char *)t + 0x1D0), 2); Layout_Delete(((char *)t + 0x170), 2); Layout_Delete(((char *)t + 0x110), 2); Layout_Delete(((char *)t + 0xB0), 2); Layout_Delete(((char *)t + 0x50), 2); List_Release(t, 0); if (f & 1) Mem_Free(t); } }
