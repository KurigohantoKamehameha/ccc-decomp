#include "game/funcs.h"
#include "game/protos.h"
#include "game/save.h"
#include "game/layout.h"

extern int SvtSelect_vtable;
extern void PopupDialog_Dtor(void *, int);
extern void SvtSelectState_Dtor(void *, int);
typedef struct S { char p0[0x44]; void *vt; char p48[0x50 - 0x48]; Layout m50; char mB0[0xCC - 0xB0]; char mCC[0xE0 - 0xCC]; char mE0[4]; } S;
void SvtSelect_Dtor(S *s, unsigned int flags){ if (s) { s->vt = &SvtSelect_vtable; g_GameState.flags &= ~0x100000; PopupDialog_Dtor(s->mE0, 2); FileBuf_Dtor(s->mCC, 2); SvtSelectState_Dtor(s->mB0, 2); Layout_Delete(&s->m50, 2); List_Release(s, 0); if (flags & 1) Mem_Free(s); } }
