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



extern int Model_GetTextureCount(void *);
extern void Model_MakePaletteSepia(void *,int),Palette_ToSepia(int,int,int);
extern int Palette_GetKind(Mesh *),Palette_GetFormat(Mesh *);
void Actor_MakeSepia(Actor *actor)
{
    void *resource = ((char *)&actor->resource);
    int count = Model_GetTextureCount(resource);
    int i = 0;
    for (; i < count; ++i) {
        Model_MakePaletteSepia(resource, i);
    }

    Model *model = ((Model *)actor->textureSet);
    if (model) {
        int count = model->count;
        int j = 0;
        int offset = 0;
        if (j < count) do {
            Part *part = ((Entry *)((char *)((Model *)actor->textureSet)->entries + offset))->part;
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
