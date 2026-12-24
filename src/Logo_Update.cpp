#include "game/vec.h"
#include "game/logo_funcs.h"
#include "game/surface_funcs.h"
#include "game/task_funcs.h"
#include "game/logo_globals.h"
#include "game/task_globals.h"

extern "C" {
typedef struct Surface {
    Vec2A position;
    char pad10[16];
    unsigned int color;
    int mode, flags;
    char pad2C[12];
    int active;
    char pad3C[20];
} Surface;

typedef struct Logo {
    char pad[0x44];
    void *table;
    char gap[8];
    Surface surface;
    int fA0, fA4, fA8, fAC, fB0, fB4, fB8, index;
} Logo;

extern char Logo_vtable[1];

Logo *Logo_Update(Logo *logo)
{
    Task_Ctor((Task *)logo, 0);
    logo->table = Logo_vtable;
    Surface *surface = &logo->surface;
    Surface_Ctor(surface);
    logo->fA0 = 0;
    logo->fB4 = 0;
    logo->fB8 = 0;
    logo->fA8 = 0;
    logo->fAC = 0;
    logo->fB0 = 0;
    logo->fA4 = 0;
    logo->index = 0;
    Vec2A origin;
    origin.x = origin.y = 0.0f;
    surface->position = origin;
    Surface_SetResource(surface, g_LogoImages[logo->index]);
    logo->surface.color = 0xFFFFFFFFu;
    logo->surface.color &= 0xFFFFFF;
    logo->surface.mode = 1;
    logo->surface.flags = 0;
    logo->surface.active = 1;
    Task_AddChild((Task *)g_RootTask, (Task *)logo);
    Task_SetPriority((Task *)logo, 7);
    return logo;
}
}
