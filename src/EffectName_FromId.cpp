extern "C" {
typedef struct Ent {
    int used;
    const char *name;
} Ent;

extern char D_08B6C988[];
extern char D_08A1FA1C[];
Ent *EffectName_FindPrefix(int);
int sprintf(char *, const char *, ...);

char *EffectName_FromId(int id)
{
    int type = (id >> 24) & 0xFF;
    int hi = (id >> 12) & 0xFFF;
    int lo = id & 0xFFF;
    if (type == 1 || type == 2 || type == 3 || type == 4) {
        Ent *e = EffectName_FindPrefix(id);
        if (e && e->used) {
            sprintf(D_08B6C988, D_08A1FA1C, e->name, hi, lo);
            return D_08B6C988;
        }
    }
    return 0;
}
}
