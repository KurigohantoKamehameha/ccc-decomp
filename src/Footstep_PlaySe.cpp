#include "game/vec.h"
#include "game/save.h"
#include "game/game_flags.h"

extern "C" {
extern void *g_Sound;
int Footstep_GetEffectId(void);
int BgField_CheckCurrentWalkable(const Vec3WA *);
void Sound_PlaySeAtPos(void *, int, Vec3WA *, float, float, float, float);
}

extern "C" void Footstep_PlaySe(void *self, int k, int mask, const Vec3WA *pos)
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
        Sound_PlaySeAtPos(g_Sound, id, &p, 5.0f, 24.0f, 1.0f, 0.5f);
    }
}
