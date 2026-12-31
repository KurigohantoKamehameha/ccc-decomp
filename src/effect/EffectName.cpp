#include "game/ref.h"
#include "game/addr.h"
#include "game/unsized.h"
#include "game/effect_name_funcs.h"
#include "game/libc_funcs.h"

struct EffectNamePrefix {
    int used;
    REF(const char) name;
    int f8;
    int fC;
};

extern "C" {
extern char g_EffectNameBuffer[];
extern EffectNamePrefix D_08A1F9C4[UNSIZED];
}

void *EffectName_FindPrefix(Addr id)
{
    UAddr type = (id >> 24) & 0xFF;
    if (type < 0x30)
        return &D_08A1F9C4[type];
    return 0;
}

char *EffectName_FromId(Addr id)
{
    Addr type = (id >> 24) & 0xFF;
    Addr hi = (id >> 12) & 0xFFF;
    Addr lo = id & 0xFFF;
    if (type == 1 || type == 2 || type == 3 || type == 4) {
        EffectNamePrefix *entry = (EffectNamePrefix *)EffectName_FindPrefix(id);
        if (entry && entry->used) {
            sprintf(g_EffectNameBuffer, "%s%03d%03d", entry->name, hi, lo);
            return g_EffectNameBuffer;
        }
    }
    return 0;
}
