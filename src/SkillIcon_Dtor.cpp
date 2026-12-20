#include "game/funcs.h"
struct T { char p0[0x44]; void *f44; };
extern "C" char D_08A2C828[1];
extern "C" void func_089A1B70(void *, int);
extern "C" void SkillIcon_Dtor(struct T *t, int f){ if (t) { t->f44 = (void *)D_08A2C828; Layout_Release(((char *)t + 0x50)); LayoutRes_Unload(0x22); func_089A1B70(((char *)t + 0xB0), 2); Layout_Delete((int)(((char *)t + 0x50)), 2); List_Release(t, 0); if (f & 1) Mem_Free(t); } }
