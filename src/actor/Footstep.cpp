#include "game/area_funcs.h"
#include "game/bg_field_funcs.h"
#include "game/footstep_funcs.h"
#include "game/game_flags.h"
#include "game/save.h"
#include "game/sound_funcs.h"
#include "game/sound_globals.h"
#include "game/vec.h"

typedef struct BgField {
    int id;
} BgField;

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

void Footstep_PlaySe(void *self, int k, int mask, const Vec3WA *pos)
{
    int id = -1;
    if ((*(int *)&g_GameState.flags) & 0x80000000)
        return;
    if ((*(int *)&g_GameState.flags) & GAME_DUNGEON) {
        if (Footstep_GetEffectId() == 0x222600D) {
            switch (k) {
            case 0:
                id = 0x8B;
                break;
            case 1:
                id = 0x8B;
                break;
            }
        } else if (g_GameState.area == 0x6C)
            id = 0x213;
        else if (!BgField_CheckCurrentWalkable(pos)) {
            switch (k) {
            case 0:
                id = 0x1C;
                break;
            case 1:
                id = 0x1D;
                break;
            }
        } else {
            switch (k) {
            case 0:
                id = 0x10;
                break;
            case 1:
                id = 0x24;
                break;
            }
        }
    } else {
        int scene = g_GameState.area;
        if (scene == 2 || scene == 0x18 || scene == 0x22) {
            if (mask & 0x8) {
                {
                    switch (k) {
                    case 0:
                        id = 0x10;
                        break;
                    case 1:
                        id = 0x24;
                        break;
                    }
                }
            } else if (mask & 0x10) {
                {
                    switch (k) {
                    case 0:
                        id = 0x11;
                        break;
                    case 1:
                        id = 0x25;
                        break;
                    }
                }
            } else if (mask & 0x20) {
                {
                    switch (k) {
                    case 0:
                        id = 0x12;
                        break;
                    case 1:
                        id = 0x26;
                        break;
                    }
                }
            } else if (mask & 0x40) {
                {
                    switch (k) {
                    case 0:
                        id = 0x13;
                        break;
                    case 1:
                        id = 0x27;
                        break;
                    }
                }
            } else if (mask & 0x80) {
                {
                    switch (k) {
                    case 0:
                        id = 0x14;
                        break;
                    case 1:
                        id = 0x28;
                        break;
                    }
                }
            } else if (mask & 0x100) {
                {
                    switch (k) {
                    case 0:
                        id = 0x15;
                        break;
                    case 1:
                        id = 0x29;
                        break;
                    }
                }
            }
        } else {
            switch (scene) {
            case 25:
            case 26: {
                switch (k) {
                case 0:
                    id = 0x216;
                    break;
                case 1:
                    id = 0x217;
                    break;
                }
            } break;
            case 9:
            case 27:
            case 28:
            case 30:
            case 31:
            case 35:
            case 37: {
                switch (k) {
                case 0:
                    id = 0x218;
                    break;
                case 1:
                    id = 0x219;
                    break;
                }
            } break;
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
            case 33: {
                switch (k) {
                case 0:
                    id = 0x10;
                    break;
                case 1:
                    id = 0x24;
                    break;
                }
            } break;
            case 6: {
                switch (k) {
                case 0:
                    id = 0x11;
                    break;
                case 1:
                    id = 0x25;
                    break;
                }
            } break;
            }
        }
    }
    if (id != -1) {
        Vec3WA p;
        if (pos)
            p = *pos;
        Sound_PlaySeAtPos((int)g_Sound, id, &p, 5.0f, 24.0f, 1.0f, 0.5f);
    }
}
