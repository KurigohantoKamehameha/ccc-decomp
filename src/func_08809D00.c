#include "game/actor.h"

typedef struct {
    char pad[12];
    int value;
} Mesh;

typedef struct {
    char pad[12];
    Mesh *mesh;
} Part;

typedef struct {
    char pad[0x14];
    Part *part;
} Entry;

typedef struct {
    int f0,count;
    Entry *entries;
} Model;



extern int func_088FD684(void *);
extern void func_088FE8F8(void *,int),Palette_ToSepia(int,int,int);
extern int Palette_GetKind(Mesh *),Palette_GetFormat(Mesh *);
void func_08809D00(Actor *a)
{
    void *resource = ((char *)&a->resource);
    int count = func_088FD684(resource);
    int i = 0;
    for (; i < count; ++i) {
        func_088FE8F8(resource, i);
    }

    Model *model = ((Model *)a->f8E0);
    if (model) {
        int count = model->count;
        int j = 0;
        int offset = 0;
        if (j < count) do {
            Part *part = ((Entry *)((char *)((Model *)a->f8E0)->entries + offset))->part;
            if (part && part->mesh) {
                Mesh *mesh = part->mesh;
                int first = Palette_GetKind(mesh);
                int second = Palette_GetFormat(part->mesh);
                Palette_ToSepia(first, second, part->mesh->value);
            }
            ++j;
            offset += sizeof(Entry);
        } while (j < count);
    }
}
