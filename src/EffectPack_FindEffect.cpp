#include "game/effect_pack.h"

struct P { const char *name; int val; };

extern "C" int strlen(const char *);
extern "C" int strncasecmp(const char *, const char *, int);
extern "C" int EffectPack_FindEffect(EffectPack *e, const char *s)
{
    int n = e->textureCount;
    int len = strlen(s);
    if (!e->id || !n || !s) return 0;
    for (int i = 0; i < n; i++) {
        const char *nm = ((P *)e->textures)[i].name;
        if (nm && strncasecmp(s, nm, len) == 0) return ((P *)e->textures)[i].val;
    }
    return 0;
}
