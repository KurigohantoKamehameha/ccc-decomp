#include "game/effect_name_funcs.h"
#include "game/libc_funcs.h"

extern "C" {
typedef struct Ent {
    int used;
    const char *name;
} Ent;

extern char D_08B6C988[];
extern char D_08A1FA1C[];

char *EffectName_FromId(int id)
{
    int type = (id >> 24) & 0xFF;
    int hi = (id >> 12) & 0xFFF;
    int lo = id & 0xFFF;
    if (type == 1 || type == 2 || type == 3 || type == 4) {
        Ent *e = (Ent *)EffectName_FindPrefix(id);
        if (e && e->used) {
            sprintf(D_08B6C988, D_08A1FA1C, e->name, hi, lo);
            return D_08B6C988;
        }
    }
    return 0;
}
}
