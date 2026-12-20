typedef struct { char name[128], second[128]; int packed, state; } State;
extern const char *D_08A28F24;
extern void TexBank_Free(int);
extern void *memset(void *, int, unsigned int);
extern void *memcpy(void *, const void *, unsigned int);
extern unsigned int strlen(const char *);
extern void Pak_ReleaseByName(const char *);
extern void Pak_Release(const char *);
void func_088A2E8C(State *s)
{
    char name[128];
    unsigned int length;
    char *tail;
    const char *suffix;
    TexBank_Free(s->packed >> 16);
    memset(name, 0, sizeof(name));
    length = strlen(s->name);
    memcpy(name, s->name, length);
    suffix = D_08A28F24;
    tail = name + length;
    memcpy(tail, suffix, strlen(suffix));
    Pak_ReleaseByName(name);
    Pak_Release(name);
    memset(s->second, 0, sizeof(s->second));
    memset(s->name, 0, sizeof(s->name));
    s->state = 0;
}
