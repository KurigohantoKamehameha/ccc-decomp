#include "game/funcs.h"
#include "game/protos.h"

struct G {
    char pad[0x100];
    char *p;
    char pad2[0xC];
    char a[0x40];
    char b[4];
};
extern "C" struct G g_EffectContext;
extern "C" void *EffectCamera_GetView(void *);

extern "C" void EffectContext_UpdateWorldView(void)
{
    char buf[0x40];
    void *r = EffectCamera_GetView(buf);
    Vfpu_Mat4Mul(g_EffectContext.b, r, g_EffectContext.p + 0x10);
}
