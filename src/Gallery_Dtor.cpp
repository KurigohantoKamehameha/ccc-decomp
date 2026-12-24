#include "game/layout.h"

struct T { char p0[0x44]; void *f44; };
extern "C" char Gallery_vtable[1];
extern "C" void FileBuf_Dtor(void *, int);
extern "C" void Layout_Dtor(void *, int);
extern "C" void Layout_Delete(void *, int);
extern "C" void Surface_Dtor(void *, int);
extern "C" void List_Release(void *, int);
extern "C" void GalleryState_Dtor(void *, int);
extern "C" void Mem_Free(void *);
extern "C" void Gallery_Dtor(struct T *t, int f){ if (t) { t->f44 = (void *)Gallery_vtable; FileBuf_Dtor(((char *)t + 0x1C4), 2); Layout_Dtor(((char *)t + 0x140), 2); GalleryState_Dtor(((char *)t + 0x100), 2); Surface_Dtor(((char *)t + 0xB0), 2); Layout_Delete(((char *)t + 0x50), 2); List_Release(t, 0); if (f & 1) Mem_Free(t); } }
