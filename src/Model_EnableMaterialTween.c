#include "game/model.h"

typedef struct Ent { char name[0x20]; char pad[0x1C]; } Ent;
typedef struct Hdr { char p[0x10]; int n; Ent *e; } Hdr;
typedef struct Slot { int a; int b; int v; int c; } Slot;

void *memset(void *, int, unsigned int);
void *memcpy(void *, const void *, unsigned int);
int strcmp(const char *, const char *);
void Model_EnableMaterialTween(Model *o, const char *name)
{
    char buf[0x21]; int i; int v = 0;
    for (i = 0; i < ((Hdr *)o->data)->n; i++) {
        const char *src = ((Hdr *)o->data)->e[i].name;
        memset(buf, 0, 0x21);
        memcpy(buf, src, 0x20);
        if (strcmp(buf, name) == 0) { v = ((Slot *)o->materials)[i].v; break; }
    }
    if (v) o->flags |= 0x400;
}
