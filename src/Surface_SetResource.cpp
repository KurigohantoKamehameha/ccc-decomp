#include "game/panel_surface.h"
#include "game/surface_funcs.h"
#include "game/tex_bank_funcs.h"

extern "C" {
typedef struct Tile
{
    char pad[0x14];
    unsigned int flags;
} Tile;

typedef struct Image
{
    char pad[8];
    Tile *tile;
} Image;

typedef struct Resource
{
    char pad[4];
    int width;
    int height;
    char padC[8];
    Image *image;
} Resource;

extern unsigned int g_SurfaceFlagsAlways;

void Surface_SetResource(Surface *surface, int id)
{
    surface->image = id;
    surface->width = 0;
    surface->height = 0;
    unsigned int clear = ~g_SurfaceFlagsAlways;
    surface->flags &= clear;
    if (id == -1)
        return;
    Resource *resource = (Resource *)TexBank_GetImage(id);
    if (!resource)
        return;
    surface->width = resource->width;
    surface->height = resource->height;
    if (surface->width <= 0)
        return;
    if (surface->height <= 0)
        return;
    Image *image = resource->image;
    if (!image)
        return;
    Tile *tile = image->tile;
    if (!tile)
        return;
    if (tile->flags & 1u) {
        surface->flags |= 1u;
    } else {
        surface->flags |= 2u;
        return;
    }
}
}
