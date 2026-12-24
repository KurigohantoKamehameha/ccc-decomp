#include "game/layout.h"

struct T { char p0[0x44]; void *f44; };
extern "C" char ItemMenu_vtable[1];
extern "C" void FileBuf_Dtor(void *, int);
extern "C" void Layout_Dtor(void *, int);
extern "C" void ScrollBar_Dtor(void *, int);
extern "C" void Layout_Delete(void *, int);
extern "C" void ListCursor_Dtor(void *, int);
extern "C" void List_Release(void *, int);
extern "C" void __vec_delete(void *, int, int, void *, int, int);
extern "C" void ItemMenuState_Dtor(void *, int);
extern "C" void ItemMenuRow_Dtor(void);
extern "C" void ItemMenuIcon_Dtor(void);
extern "C" void Mem_Free(void *);
extern "C" void ItemMenu_Dtor(struct T *t, int f){ if (t) { t->f44 = (void *)ItemMenu_vtable; ItemMenuState_Dtor(((char *)t + 0xA8C), 2); FileBuf_Dtor(((char *)t + 0xA80), 2); ScrollBar_Dtor(((char *)t + 0x9F0), 2); ListCursor_Dtor(((char *)t + 0x9DC), 2); ListCursor_Dtor(((char *)t + 0x9D0), 2); Layout_Dtor(((char *)t + 0x970), 2); __vec_delete(((char *)t + 0x830), 2, 0xA0, ItemMenuIcon_Dtor, 0, 0); __vec_delete(((char *)t + 0xB0), 6, 0x140, ItemMenuRow_Dtor, 0, 0); Layout_Delete(((char *)t + 0x50), 2); List_Release(t, 0); if (f & 1) Mem_Free(t); } }
