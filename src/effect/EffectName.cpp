#include "game/effect_name_funcs.h"
#include "game/libc_funcs.h"

extern "C" {
extern char D_08B6C988[];
extern char D_08A1FA1C[];
}

struct Q16 {
    int a[4];
};

extern "C" {
extern struct Q16 D_08A1F9C4[1];
}

void *EffectName_FindPrefix(int id)
{
    unsigned type = (id >> 24) & 0xFF;
    if (type < 0x30)
        return &D_08A1F9C4[type];
    return 0;
}

typedef struct Ent {
    int used;
    const char *name;
} Ent;

char *EffectName_FromId(int id)
{
    int type = (id >> 24) & 0xFF;
    int hi = (id >> 12) & 0xFFF;
    int lo = id & 0xFFF;
    if (type == 1 || type == 2 || type == 3 || type == 4) {
        Ent *entry = (Ent *)EffectName_FindPrefix(id);
        if (entry && entry->used) {
            sprintf(D_08B6C988, D_08A1FA1C, entry->name, hi, lo);
            return D_08B6C988;
        }
    }
    return 0;
}
