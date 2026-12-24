#include "game/funcs.h"
#include "game/protos.h"
#include "game/save.h"
#include "game/layout.h"
#include "game/svt_select.h"
extern int SvtSelect_vtable;
extern void PopupDialog_Dtor(void *, int);
extern void SvtSelectState_Dtor(void *, int);

void SvtSelect_Dtor(SvtSelect *s, unsigned int flags){ if (s) { s->vtable = &SvtSelect_vtable; g_GameState.flags &= ~0x100000; PopupDialog_Dtor(((char *)&s->dialog), 2); FileBuf_Dtor(((char *)&s->text), 2); SvtSelectState_Dtor(((char *)&s->state), 2); Layout_Delete(&s->layout, 2); List_Release(s, 0); if (flags & 1) Mem_Free(s); } }
