#include "game/vec.h"
#include "game/dead_end_funcs.h"
#include "game/surface_funcs.h"
#include "game/tex_bank_funcs.h"

extern "C" {
typedef struct Sequence
{
    char pad00[0x10];
    int step;
} Sequence;

typedef struct StateHandler StateHandler;

typedef struct Surface
{
    Vec2A position;
    char pad10[0x10];
    unsigned int color;
    int visible;
    char pad28[0x10];
    int enabled;
    char pad3C[0x14];
} Surface;

typedef struct Menu
{
    char pad00[0x50];
    Surface surface;
    Sequence sequence;
    unsigned char waiting;
    char padB5[3];
    int alpha;
    int fadeFrames;
    int reason;
} Menu;

extern const StateHandler DeadEnd_UpdateMain_method;
extern const StateHandler DeadEnd_Unload_method;
extern void DeadEnd_SetState(Sequence *, const StateHandler *, unsigned char);
extern const char s_interface_deadend_deadend_txb[1];
extern const char s_interface_deadend_badend_txb[1];
extern const char s_interface_deadend_neverend_txb[1];
extern const char s_interface_deadend_fin_txb[1];
extern const char s_interface_deadend_continued_txb[1];

void DeadEnd_LoadAssets(Menu *menu)
{
    switch (menu->sequence.step) {
    case 0: {
        const char *paths[5] = {s_interface_deadend_deadend_txb, s_interface_deadend_badend_txb,
            s_interface_deadend_neverend_txb, s_interface_deadend_fin_txb, s_interface_deadend_continued_txb};
        int reason = menu->reason;
        if (reason < 0) {
            reason = 0;
        } else if ((unsigned int)reason >= 5) {
            reason = 4;
        }
        if (!TexBank_Load((char *)paths[reason], 0x193, 0)) {
            DeadEnd_SetState(&menu->sequence, &DeadEnd_Unload_method, 0);
        }
        DeadEnd_SetPhase((ScreenState *)&menu->sequence, 1);
        break;
    }
    case 1: {
        Vec2A origin;
        origin.x = 0.0f;
        origin.y = 0.0f;
        menu->surface.position = origin;
        Surface_SetResource(&menu->surface, 0x1930000);
        menu->surface.color = 0xFFFFFFFFu;
        menu->surface.color &= 0x00FFFFFFu;
        menu->surface.enabled = 1;
        menu->surface.visible = 1;
        DeadEnd_SetState(&menu->sequence, &DeadEnd_UpdateMain_method, 0);
        break;
    }
    }
}
}
