#ifdef __cplusplus
extern "C" {
#endif
typedef struct Flags {
    unsigned int b0 : 1, b1 : 1, b2 : 1, b3 : 1, rest : 28;
} Flags;

typedef struct Hdr {
    unsigned short off;
} Hdr;

extern Flags g_EffectSystem;
int EffectPackPool_FindEffect(int *, void *, void *);
int EffectLists_NewEffect(void *, void *, int, int);

int EffectSystem_CreateByName(void *p, int z)
{
    int n;

    union {
        Hdr *h;
        char *c;
    } u;

    if ((g_EffectSystem.b2 || g_EffectSystem.b3) && p) {
        if (EffectPackPool_FindEffect(&n, &u, p)) {
            if (u.h->off)
                return EffectLists_NewEffect(u.h, u.c + u.h->off, n, z);
        }
    }
    return 0;
}
#ifdef __cplusplus
}
#endif
