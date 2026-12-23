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
    unsigned char red, green, blue, alpha;
} Color;

extern char D_089A8080[1];
extern int Model_FindTextureIndexLike(void *, const char *);
extern Part *Model_GetTexture(void *, int);
extern int Model_GetPaletteKind(void *, int);
extern int Model_GetPaletteFormat(void *, int);
extern void Palette_SetColor(int, int, int, int, int, int, int, int);

void Actor_SetGlassColor(Actor *actor, const Color *colors, int count)
{
    if (!colors) {
        return;
    }
    void *resource = ((char *)&actor->resource);
    int index = Model_FindTextureIndexLike(resource, D_089A8080);
    if (index < 0) {
        return;
    }
    Part *part = Model_GetTexture(resource, index);
    if (!part || !part->mesh) {
        return;
    }
    int first = Model_GetPaletteKind(resource, index);
    int second = Model_GetPaletteFormat(resource, index);
    int colorIndex = 0;
    if (colorIndex < count) do {
        Palette_SetColor(first, second, part->mesh->value, colorIndex,
                      colors[colorIndex].red, colors[colorIndex].green,
                      colors[colorIndex].blue, colors[colorIndex].alpha);
        ++colorIndex;
    } while (colorIndex < count);
}
