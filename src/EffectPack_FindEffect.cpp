#include "game/effect_pack.h"

struct P {
    const char *name;
    int val;
};

extern "C" int strlen(const char *);
extern "C" int strncasecmp(const char *, const char *, int);

extern "C" int EffectPack_FindEffect(EffectPack *e, const char *s)
{
    int n = e->effectCount;
    int len = strlen(s);
    if (!e->id || !n || !s)
        return 0;
    for (int i = 0; i < n; i++) {
        const char *nm = ((P *)e->effects)[i].name;
        if (nm && strncasecmp(s, nm, len) == 0)
            return ((P *)e->effects)[i].val;
    }
    return 0;
}
