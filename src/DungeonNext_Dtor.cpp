#include "game/layout.h"

struct T { char p0[0x44]; void *f44; };
extern "C" char DungeonNext_vtable[1];
extern "C" void FileRef_Free(void *);
extern "C" void FileBuf_Dtor(void *, int);
extern "C" void FileBuf_Release(void *);
extern "C" void Layout_Delete(void *, int);
extern "C" void Layout_Release(void *);
extern "C" void LayoutRes_Unload(int);
extern "C" void List_Release(void *, int);
extern "C" void Mem_Free(void *);
extern "C" void DungeonNext_Dtor(struct T *t, int f){ if (t) { t->f44 = (void *)DungeonNext_vtable; FileBuf_Release(((char *)t + 0xB8)); Layout_Release(((char *)t + 0x50)); FileRef_Free(((char *)t + 0xB0)); LayoutRes_Unload(0x4E); FileBuf_Dtor(((char *)t + 0xB8), 2); Layout_Delete(((char *)t + 0x50), 2); List_Release(t, 0); if (f & 1) Mem_Free(t); } }
