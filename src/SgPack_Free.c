#include "game/funcs.h"
#include "game/protos.h"
typedef struct { char name[128], second[128]; int packed, state; } State;
extern const char *g_SgPackPakExt;
extern void *memset(void *, int, unsigned int);
extern void *memcpy(void *, const void *, unsigned int);
extern unsigned int strlen(const char *);
void SgPack_Free(State *s)
{
    char name[128];
    unsigned int length;
    char *tail;
    const char *suffix;
    TexBank_Free(s->packed >> 16);
    memset(name, 0, sizeof(name));
    length = strlen(s->name);
    memcpy(name, s->name, length);
    suffix = g_SgPackPakExt;
    tail = name + length;
    memcpy(tail, suffix, strlen(suffix));
    Pak_ReleaseByName(name);
    Pak_Release(name);
    memset(s->second, 0, sizeof(s->second));
    memset(s->name, 0, sizeof(s->name));
    s->state = 0;
}
