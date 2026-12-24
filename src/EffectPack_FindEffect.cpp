#include "game/effect_pack.h"
#include "game/effect_pack_funcs.h"
#include "game/libc_funcs.h"

struct P {
    const char *name;
    int val;
};

int EffectPack_FindEffect(EffectPack *effectPack, const char *s)
{
    int n = effectPack->effectCount;
    int len = strlen(s);
    if (!effectPack->id || !n || !s)
        return 0;
    for (int i = 0; i < n; i++) {
        const char *nm = ((P *)effectPack->effects)[i].name;
        if (nm && strncasecmp(s, nm, len) == 0)
            return ((P *)effectPack->effects)[i].val;
    }
    return 0;
}
