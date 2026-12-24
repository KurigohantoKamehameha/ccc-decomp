#include "game/layout.h"
#include "game/dungeon_next.h"
extern "C" char DungeonNext_vtable[1];
extern "C" void FileRef_Free(void *);
extern "C" void FileBuf_Dtor(void *, int);
extern "C" void FileBuf_Release(void *);
extern "C" void Layout_Delete(void *, int);
extern "C" void Layout_Release(void *);
extern "C" void LayoutRes_Unload(int);
extern "C" void List_Release(void *, int);
extern "C" void Mem_Free(void *);
extern "C" void DungeonNext_Dtor(struct DungeonNext *t, int f){ if (t) { t->vtable = (void *)DungeonNext_vtable; FileBuf_Release(((char *)t + 0xB8)); Layout_Release(((char *)t + 0x50)); FileRef_Free(((char *)t + 0xB0)); LayoutRes_Unload(0x4E); FileBuf_Dtor(((char *)t + 0xB8), 2); Layout_Delete(((char *)t + 0x50), 2); List_Release(t, 0); if (f & 1) Mem_Free(t); } }
