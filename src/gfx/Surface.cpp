#include "game/ref.h"
#include "game/gfx_funcs.h"
#include "game/gfx_vertex.h"
#include "game/mem_funcs.h"
#include "game/panel_surface.h"
#include "game/surface_funcs.h"
#include "game/surface_globals.h"
#include "game/tex_bank_funcs.h"
#include "game/tex_ref.h"
#include "game/texture.h"
#include "game/vec.h"
#include "game/gfx_cmd.h"

inline void SetVtable(Surface *surface, void *vtable)
{
    *(REF(void) *)((char *)surface + 0x44) = vtable;
}

Surface *Surface_Ctor(Surface *surface)
{
    SetVtable(surface, &Surface_vtable);
    surface->pos.x = 0.0f;
    surface->pos.y = 0.0f;
    surface->scaleX = 1.0f;
    surface->scaleY = 1.0f;
    surface->color = -1;
    surface->layer = 0;
    surface->priority = 0;
    surface->f30 = 0.0f;
    surface->flags = 0;
    surface->enabled = 0;
    surface->width = 0;
    surface->height = 0;
    Surface_SetResource(surface, -1);
    return surface;
}

void Surface_Dtor(Surface *surface, int flag)
{
    if (surface) {
        SetVtable(surface, Surface_vtable);
        if (flag & 1)
            Mem_Free(surface);
    }
}

void Surface_SetResource(Surface *surface, int id)
{
    surface->image = id;
    surface->width = 0;
    surface->height = 0;
    unsigned int clear = ~g_SurfaceFlagsAlways;
    surface->flags &= clear;
    if (id == -1)
        return;
    TexRef *resource = TexBank_GetImage(id);
    if (!resource)
        return;
    surface->width = resource->width;
    surface->height = resource->height;
    if (surface->width <= 0)
        return;
    if (surface->height <= 0)
        return;
    Texture *image = resource->texture;
    if (!image)
        return;
    TexImage *tile = image->image;
    if (!tile)
        return;
    if (tile->flags & TEX_IMAGE_TILED) {
        surface->flags |= SURFACE_TILED;
    } else {
        surface->flags |= SURFACE_PLAIN;
        return;
    }
}

void Surface_FlipPriority(Surface *surface, int arg1, int arg2)
{
    surface->priority = (-surface->priority);
}

void Surface_NegatePriority(Surface *surface)
{
    if (!((surface->priority < 14) != 0)) {
        Surface_FlipPriority(surface, (surface->priority + 1), (surface->priority < 14));
        return;
    }
    surface->priority = (-(surface->priority + 1));
}

void Surface_RestorePriority(Surface *surface)
{
    if (!((surface->priority < 14) != 0)) {
        Surface_FlipPriority(surface, (-surface->priority), (surface->priority < 14));
        return;
    }
    surface->priority = ((-surface->priority) - 1);
}

static inline bool HasFlag(int flags, int mask)
{
    return (flags & mask) != 0;
}

void Surface_Draw(Surface *surface)
{
    if (HasFlag(surface->flags, SURFACE_HIDDEN))
        return;

    struct {
        char pad00[8];
        TexColorVertex vertices[4];
    } quad;

    int mode = GFX_BLEND_ALPHA;
    if (HasFlag(surface->flags, SURFACE_ADDITIVE))
        mode = GFX_BLEND_ADD;
    int flip = 0;
    if (HasFlag(surface->flags, SURFACE_FLIP_HORIZONTAL))
        flip |= GFX_FLIP_HORIZONTAL;
    if (HasFlag(surface->flags, SURFACE_FLIP_VERTICAL))
        flip |= GFX_FLIP_VERTICAL;
    float x = surface->pos.x;
    float y = surface->pos.y;
    int width = 0, height = 0;
    if (surface->enabled == 1) {
        width = surface->width;
        height = surface->height;
    }
    quad.vertices[0].x = x;
    quad.vertices[0].y = y;
    quad.vertices[1].x = x + width;
    quad.vertices[1].y = y;
    quad.vertices[2].x = x;
    quad.vertices[2].y = y + height;
    quad.vertices[3].x = x + width;
    quad.vertices[3].y = y + height;
    quad.vertices[0].color = surface->color;
    quad.vertices[1].color = surface->color;
    quad.vertices[2].color = surface->color;
    quad.vertices[3].color = surface->color;
    quad.vertices[0].u = 0;
    quad.vertices[0].v = 0;
    quad.vertices[1].u = width;
    quad.vertices[1].v = 0;
    quad.vertices[2].u = 0;
    quad.vertices[2].v = height;
    quad.vertices[3].u = width;
    quad.vertices[3].v = height;
    if (HasFlag(surface->flags, SURFACE_PLAIN))
        Gfx_DrawPoly(quad.vertices, 0, 0, mode, flip, surface->image, surface->layer, surface->priority);
    else if (surface->flags & SURFACE_TILED)
        Gfx_DrawTiledImage(0, 0, quad.vertices, mode, flip, surface->image, surface->layer, surface->priority);
}

void Surface_AddAlwaysFlag1(void)
{
    g_SurfaceFlagsAlways = (g_SurfaceFlagsAlways | 1);
}

Surface *Surface_CtorWithImage(Surface *surface, SurfacePos *pos, int id, int color, int priority, int enabled)
{
    SetVtable(surface, Surface_vtable);
    surface->pos.x = pos->x;
    surface->pos.y = pos->y;
    surface->scaleX = 1.0f;
    surface->scaleY = 1.0f;
    // Original bug: layer is never set.
    surface->color = color;
    surface->priority = priority;
    surface->f30 = 0.0f;
    surface->flags = 0;
    surface->enabled = enabled;
    surface->width = 0;
    surface->height = 0;
    Surface_SetResource(surface, id);
    return surface;
}
