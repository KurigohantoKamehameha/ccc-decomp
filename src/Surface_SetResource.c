typedef struct {
    char pad[0x14];
    unsigned int flags;
} Tile;

typedef struct {
    char pad[8];
    Tile *tile;
} Image;

typedef struct {
    char pad[4];
    int width;
    int height;
    char padC[8];
    Image *image;
} Resource;

typedef struct {
    char pad[0x2C];
    int resourceId;
    char pad30[4];
    unsigned int flags;
    char pad38[4];
    int width;
    int height;
} Surface;

extern unsigned int g_SurfaceFlagsAlways;
extern Resource *TexBank_GetImage(int id);

void Surface_SetResource(Surface *surface, int id)
{
    surface->resourceId = id;
    surface->width = 0;
    surface->height = 0;
    unsigned int clear = ~g_SurfaceFlagsAlways;
    surface->flags &= clear;
    if (id == -1) return;
    Resource *resource = TexBank_GetImage(id);
    if (!resource) return;
    surface->width = resource->width;
    surface->height = resource->height;
    if (surface->width <= 0) return;
    if (surface->height <= 0) return;
    Image *image = resource->image;
    if (!image) return;
    Tile *tile = image->tile;
    if (!tile) return;
    if (tile->flags & 1u) {
        surface->flags |= 1u;
    } else {
        surface->flags |= 2u;
        return;
    }
}
