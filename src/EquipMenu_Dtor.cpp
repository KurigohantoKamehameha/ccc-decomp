#include "game/layout.h"

struct T { char p0[0x44]; void *f44; };
extern "C" char EquipMenu_vtable[1];
extern "C" void FileBuf_Dtor(void *, int);
extern "C" void PopupDialog_Dtor(void *, int);
extern "C" void Layout_Dtor(void *, int);
extern "C" void ScrollBar_Dtor(void *, int);
extern "C" void Layout_Delete(void *, int);
extern "C" void ListCursor_Dtor(void *, int);
extern "C" void List_Release(void *, int);
extern "C" void __vec_delete(void *, int, int, void *, int, int);
extern "C" void EquipMenuState_Dtor(void *, int);
extern "C" void Surface_Dtor(void);
extern "C" void Mem_Free(void *);
extern "C" void EquipMenu_Dtor(struct T *t, int f){ if (t) { t->f44 = (void *)EquipMenu_vtable; PopupDialog_Dtor(((char *)t + 0x9C0), 2); ScrollBar_Dtor(((char *)t + 0x930), 2); FileBuf_Dtor(((char *)t + 0x91C), 2); EquipMenuState_Dtor(((char *)t + 0x8EC), 2); ListCursor_Dtor(((char *)t + 0x8E0), 2); Layout_Dtor(((char *)t + 0x880), 2); __vec_delete(((char *)t + 0x7E0), 2, 0x50, Surface_Dtor, 0, 0); __vec_delete(((char *)t + 0x600), 6, 0x50, Surface_Dtor, 0, 0); __vec_delete(((char *)t + 0x420), 6, 0x50, Surface_Dtor, 0, 0); __vec_delete(((char *)t + 0x380), 2, 0x50, Surface_Dtor, 0, 0); __vec_delete(((char *)t + 0x2E0), 2, 0x50, Surface_Dtor, 0, 0); __vec_delete(((char *)t + 0x240), 2, 0x50, Surface_Dtor, 0, 0); __vec_delete(((char *)t + 0xB0), 5, 0x50, Surface_Dtor, 0, 0); Layout_Delete(((char *)t + 0x50), 2); List_Release(t, 0); if (f & 1) Mem_Free(t); } }
