#include "game/model.h"
#include "game/model_data.h"
typedef struct Slot { int a; int b; int v; int c; } Slot;

void *memset(void *, int, unsigned int);
void *memcpy(void *, const void *, unsigned int);
int strcmp(const char *, const char *);
void Model_EnableMaterialTween(Model *o, const char *name)
{
    char buf[0x21]; int i; int v = 0;
    for (i = 0; i < ((ModelData *)o->data)->shapeCount; i++) {
        const char *src = ((ModelData *)o->data)->shapes[i].name;
        memset(buf, 0, 0x21);
        memcpy(buf, src, 0x20);
        if (strcmp(buf, name) == 0) { v = ((Slot *)o->materials)[i].v; break; }
    }
    if (v) o->flags |= 0x400;
}
