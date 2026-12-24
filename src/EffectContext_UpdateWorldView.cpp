#include "game/effect_camera_funcs.h"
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

void EffectContext_UpdateWorldView(void)
{
    char buf[0x40];
    void *r = EffectCamera_GetView(buf);
    Vfpu_Mat4Mul(((G *)&g_EffectContext)->b, r, ((G *)&g_EffectContext)->p + 0x10);
}
