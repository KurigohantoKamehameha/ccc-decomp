#include "game/funcs.h"
#include "game/layout.h"
#include "game/mode_select.h"
extern "C" char ModeSelect_vtable[1];
extern "C" void FileBuf_Dtor(void *, int);
extern "C" void PopupDialog_Dtor(void *, int);
extern "C" void Layout_Dtor(void *, int);
extern "C" void ModeSelect_Unload(void *);
extern "C" int g_ModeSelect;
extern "C" void ModeSelect_Dtor(struct ModeSelect *t, int f){ if (t) { t->vtable = (void *)ModeSelect_vtable; ModeSelect_Unload(t); g_ModeSelect = 0; PopupDialog_Dtor(((char *)t + 0xC0), 2); FileBuf_Dtor(((char *)t + 0xB0), 2); Layout_Dtor(((char *)t + 0x50), 2); List_Release(t, 0); if (f & 1) Mem_Free(t); } }
