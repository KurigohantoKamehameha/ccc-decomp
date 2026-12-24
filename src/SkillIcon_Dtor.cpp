#include "game/funcs.h"
#include "game/skill_icon.h"
extern "C" char SkillIcon_vtable[1];
extern "C" void SkillIconState_Dtor(void *, int);
extern "C" void SkillIcon_Dtor(struct SkillIcon *t, int f){ if (t) { t->vtable = (void *)SkillIcon_vtable; Layout_Release(((char *)t + 0x50)); LayoutRes_Unload(0x22); SkillIconState_Dtor(((char *)t + 0xB0), 2); Layout_Delete((int)(((char *)t + 0x50)), 2); List_Release(t, 0); if (f & 1) Mem_Free(t); } }
