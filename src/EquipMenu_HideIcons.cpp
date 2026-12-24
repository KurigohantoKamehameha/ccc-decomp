#include "game/equip_menu_funcs.h"
#include "game/surface_globals.h"

extern "C" {
typedef struct V2 V2;
typedef struct V V;

struct V2 {
    char pad[0x34];
    int f;
    char p[0x50 - 0x38];
};

struct V {
    char pad[0xB0];
    struct V2 e[5];
};

extern void EquipMenu_HideIcons(void *sArg)
{
    V *s = (V *)sArg;
    for (int i = 0; i < 5; i++) {
        (*(s->e - (-i))).f |= g_SurfaceHidden;
    }
}
}
