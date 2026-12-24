#include "game/effect_context_funcs.h"
#include "game/vfpu_funcs.h"
#include "game/effect_context_globals.h"

struct G {
    char pad[0x100];
    char *p;
    char pad2[0xC];
    char a[0x40];
    char b[4];
};

void EffectContext_UpdateInverse(void)
{
    Vfpu_Mat4InverseRigid((Mat4A *)((G *)&g_EffectContext)->a, (Mat4A *)(((G *)&g_EffectContext)->p + 0x10));
}
