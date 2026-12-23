typedef struct Ent { char name[0x20]; char pad[0x1C]; } Ent;
typedef struct Hdr { char p[0x10]; int n; Ent *e; } Hdr;
typedef struct Slot { int a; int b; int v; int c; } Slot;
typedef struct O { unsigned int flags; Hdr *h; char p[0x208]; Slot *s; } O;
void *memset(void *, int, unsigned int);
void *memcpy(void *, const void *, unsigned int);
int strcmp(const char *, const char *);
void Model_EnableMaterialTween(O *o, const char *name)
{
    char buf[0x21]; int i; int v = 0;
    for (i = 0; i < o->h->n; i++) {
        const char *src = o->h->e[i].name;
        memset(buf, 0, 0x21);
        memcpy(buf, src, 0x20);
        if (strcmp(buf, name) == 0) { v = o->s[i].v; break; }
    }
    if (v) o->flags |= 0x400;
}
