typedef struct Part { char name[0x20]; } Part;
typedef struct Mob { char pad0[0x64]; Part *parts; char pad68[0x84 - 0x68]; int count; } Mob;
int strcmp(const char *a, const char *b);
int Mob_FindPart(Mob *m, const char *name)
{
    Part *p = m->parts;
    int i;
    if (p == 0)
        return -1;
    for (i = 0; i < m->count; i++) {
        if (strcmp(p[i].name, name) == 0)
            return i;
    }
    return -1;
}
