#include "game/effect_pack.h"

struct P {
    const char *name;
    int val;
};

extern "C" int strlen(const char *);
extern "C" int strncasecmp(const char *, const char *, int);

extern "C" int EffectPack_FindEffect(EffectPack *effectPack, const char *s)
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
