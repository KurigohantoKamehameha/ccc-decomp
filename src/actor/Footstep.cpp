#include "game/addr.h"
#include "game/bg_field.h"
#include "game/area_funcs.h"
#include "game/bg_field_funcs.h"
#include "game/footstep_funcs.h"
#include "game/game_flags.h"
#include "game/save.h"
#include "game/sound_funcs.h"
#include "game/sound_globals.h"
#include "game/vec.h"

int Footstep_GetEffectId(void)
{
    int resource = -1;
    BgField *field = (BgField *)BgField_Get();
    if (field) {
        switch (field->id) {
        case 0x6C:
            return -1;
        case 0x49:
        case 0x6E:
            resource = 0x200205A;
            break;
        case 0x3B:
        case 0x44:
        case 0x6F:
        case 0xB4:
            resource = 0x2002046;
            break;
        case 0x3C:
            resource = 0x200206E;
            break;
        case 0x9C:
        case 0x9D:
            resource = 0x222600D;
            break;
        }
        if (resource < 0) {
            switch (Area_GetChapter(field->id)) {
            case 1:
                resource = 0x200200A;
                break;
            case 2:
                resource = 0x2002014;
                break;
            case 3:
                resource = 0x200201E;
                break;
            case 4:
                resource = 0x2002028;
                break;
            case 5:
                resource = 0x2002050;
                break;
            case 6:
                resource = 0x2002032;
                break;
            case 7:
                resource = 0x200203C;
                break;
            case 8:
                resource = 0x2002064;
                break;
            }
        }
    }
    return resource;
}

// Not an inline function: SNC then keeps id on the stack.
#define PICK_SE(first, second)                                                                                         \
    {                                                                                                                  \
        switch (kind) {                                                                                                \
        case 0:                                                                                                        \
            id = first;                                                                                                \
            break;                                                                                                     \
        case 1:                                                                                                        \
            id = second;                                                                                               \
            break;                                                                                                     \
        }                                                                                                              \
    }

void Footstep_PlaySe(void *self, int kind, int ground, const Vec3WA *pos)
{
    int id = -1;
    if ((int)g_GameState.flags & 0x80000000)
        return;
    if (g_GameState.flags & GAME_DUNGEON) {
        if (Footstep_GetEffectId() == 0x222600D) {
            PICK_SE(0x8B, 0x8B);
        } else if (g_GameState.area == 0x6C) {
            id = 0x213;
        } else if (!BgField_CheckCurrentWalkable(pos)) {
            PICK_SE(0x1C, 0x1D);
        } else {
            PICK_SE(0x10, 0x24);
        }
    } else {
        int scene = g_GameState.area;
        if (scene == 2 || scene == 0x18 || scene == 0x22) {
            if (ground & 0x8) {
                PICK_SE(0x10, 0x24);
            } else if (ground & 0x10) {
                PICK_SE(0x11, 0x25);
            } else if (ground & 0x20) {
                PICK_SE(0x12, 0x26);
            } else if (ground & 0x40) {
                PICK_SE(0x13, 0x27);
            } else if (ground & 0x80) {
                PICK_SE(0x14, 0x28);
            } else if (ground & 0x100) {
                PICK_SE(0x15, 0x29);
            }
        } else {
            switch (scene) {
            case 25:
            case 26:
                PICK_SE(0x216, 0x217);
                break;
            case 9:
            case 27:
            case 28:
            case 30:
            case 31:
            case 35:
            case 37:
                PICK_SE(0x218, 0x219);
                break;
            case 1:
            case 3:
            case 4:
            case 5:
            case 7:
            case 8:
            case 10:
            case 20:
            case 21:
            case 22:
            case 23:
            case 29:
            case 32:
            case 33:
                PICK_SE(0x10, 0x24);
                break;
            case 6:
                PICK_SE(0x11, 0x25);
                break;
            }
        }
    }
    if (id != -1) {
        Vec3WA p;
        if (pos)
            p = *pos;
        Sound_PlaySeAtPos((Addr)g_Sound, id, &p, 5.0f, 24.0f, 1.0f, 0.5f);
    }
}
