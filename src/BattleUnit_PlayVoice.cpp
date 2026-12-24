#include "game/battle_unit.h"
#include "game/rng.h"
#include "game/battle_unit_funcs.h"
#include "game/chara_sound_funcs.h"
#include "game/flag_funcs.h"
#include "game/libc_funcs.h"
#include "game/story_funcs.h"
#include "game/battle_unit_globals.h"
#include "game/chara_ids.h"
#include "game/story_flags.h"

struct Act {
    char pad0[0x1B90];
    int charaId;
    char pad1B94[0x6C];
};

struct BattleUnitView : BattleUnit {
    BattleUnitView *Sub() const { return (BattleUnitView *)master; }
};

inline int Cn(Rng &g, int a, int b)
{
    int i = g.Next() % 2;
    int r;
    if (i == 0)
        r = a;
    else
        r = b;
    return r;
}

inline int Is4(int id)
{
    if (id == CHARA_SABER || id == CHARA_ARCHER || id == CHARA_CASTER || id == CHARA_GILGAMESH)
        return 1;
    return 0;
}

inline int Fv(BattleUnitView *u)
{
    int v = 0x48;
    BattleUnitView *t;
    if (u->kind == CHARA_GAWAIN_2 && (t = (BattleUnitView *)u->foe) && t->master && t->Sub()->kind == 1)
        v = 0x49;
    return v;
}

int BattleUnit_PlayVoice(BattleUnit *unit, int kind, int x)
{
    int r = -1;
    int v = r;
    int id = unit->kind;
    int p = Is4(id);
    int bd = Story_IsEarly();
    int n;
    if (p && Flag_Get(FLAG_AI_MOTIONS_OFF)) {
        switch (kind) {
        case 0:
            v = 0xA8;
            break;
        case 1:
            v = 0xA9;
            break;
        case 2:
            v = 0xAA;
            break;
        case 3:
            v = 0xAB;
            break;
        case 4:
            v = 0xAC;
            break;
        case 5:
            v = 0xAD;
            break;
        case 6:
            v = 0xAE;
            break;
        case 0x2D:
            v = 0xAF;
            break;
        case 0x2E:
            v = 0xB0;
            break;
        case 7:
            v = unit->kind == CHARA_CASTER ? 0x32 : 0x31;
            break;
        }
        if (v != -1)
            r = CharaSound_PlayVoice(unit->kind, v, 0, 0x7F);
    } else {
        Rng g;
        switch (kind) {
        case 0x0:
            v = g.Next() % 100 < 50 ? 0x21 : 0x22;
            break;
        case 0x1:
            v = g.Next() % 100 < 50 ? 0x23 : 0x24;
            break;
        case 0x2:
            v = g.Next() % 100 < 50 ? 0x25 : 0x26;
            break;
        case 0x3:
            v = g.Next() % 100 < 50 ? 0x27 : 0x28;
            break;
        case 0x4:
            v = g.Next() % 100 < 50 ? 0x29 : 0x2A;
            break;
        case 0x5:
            v = g.Next() % 100 < 50 ? 0x2B : 0x2C;
            break;
        case 0x6:
            v = g.Next() % 100 < 50 ? 0x2D : 0x2E;
            break;
        case 0x2D:
            v = g.Next() % 100 < 50 ? 0x96 : 0x97;
            break;
        case 0x2E:
            v = g.Next() % 100 < 50 ? 0x98 : 0x99;
            break;
        case 7:
            if (unit->kind == CHARA_ARCHER || unit->kind == CHARA_ARCHER_3)
                v = 0x2F;
            else
                v = g.Next() % 100 < 50 ? 0x2F : 0x30;
            break;
        case 8:
            v = 0x37;
            break;
        case 9:
            if (p)
                v = bd ? 0x38 : 0x39;
            else
                v = 0x38;
            break;
        case 0xA:
            if (p)
                v = Cn(g, 0x3A, 0x3B);
            break;
        case 0x18:
            v = 0xB4;
            break;
        case 0x17:
            v = 0xB3;
            break;
        case 0xB:
            v = 0xB1;
            break;
        case 0xC:
            v = 0xB2;
            break;
        case 0x2F:
            v = 0x57;
            break;
        case 0x30:
            v = 0x58;
            break;
        case 0x31:
            v = 0x59;
            break;
        case 0x33:
            v = 0x5B;
            break;
        case 0x34:
            v = 0x6A;
            break;
        case 0xE:
            if (p) {
                if (bd) {
                    int a[3];
                    a[0] = 0x48;
                    a[1] = 0x49;
                    a[2] = 0x4A;
                    n = 3;
                    v = a[g.Next() % n];
                } else if (unit->kind == CHARA_ARCHER && unit->master && unit->master->kind == 1) {
                    int a[3];
                    a[0] = 0x4B;
                    a[1] = 0x4C;
                    a[2] = 0xBE;
                    n = 3;
                    v = a[g.Next() % n];
                } else {
                    int a[3];
                    a[0] = 0x4B;
                    a[1] = 0x4C;
                    a[2] = 0x4D;
                    n = 3;
                    v = a[g.Next() % n];
                }
            } else {
                v = Fv((BattleUnitView *)unit);
            }
            break;
        case 0xF:
            if (p) {
                if (bd) {
                    if (unit->kind == CHARA_ARCHER && unit->master && unit->master->kind == 1) {
                        int a[3];
                        a[0] = 0x4E;
                        a[1] = 0x4F;
                        a[2] = 0xBF;
                        n = 3;
                        v = a[g.Next() % n];
                    } else {
                        int a[3];
                        a[0] = 0x4E;
                        a[1] = 0x4F;
                        a[2] = 0x50;
                        n = 3;
                        v = a[g.Next() % n];
                    }
                } else {
                    int a[3];
                    a[0] = 0x51;
                    a[1] = 0x52;
                    a[2] = 0x53;
                    n = 3;
                    v = a[g.Next() % n];
                }
            } else if (((Act *)unit->actor)->charaId == 0x67) {
                if (!g_UnitVoicesPlayed) {
                    int a[2];
                    a[0] = 0x57;
                    a[1] = 0x58;
                    n = 2;
                    int i = g.Next() % n;
                    v = a[i];
                    if (i == 0)
                        g_UnitVoicesPlayed |= 1;
                    else
                        g_UnitVoicesPlayed |= 2;
                } else if (!(g_UnitVoicesPlayed & 1)) {
                    v = 0x57;
                    g_UnitVoicesPlayed |= 1;
                } else if (!(g_UnitVoicesPlayed & 2)) {
                    v = 0x58;
                    g_UnitVoicesPlayed |= 2;
                }
            } else
                v = 0x4E;
            break;
        case 0x1D:
            v = ((Act *)unit->actor)->charaId == 0x44 ? 0x9A : 0x60;
            break;
        case 0x1E:
            v = ((Act *)unit->actor)->charaId == 0x44 ? 0x9B : 0x61;
            break;
        case 0x10:
            v = 0x54;
            break;
        case 0x11:
            v = g.Next() % 2 == 0 ? 0x55 : 0x56;
            break;
        case 0x1F:
            v = ((Act *)unit->actor)->charaId == 0x44 ? 0x9D : 0x63;
            break;
        case 0x20:
            v = ((Act *)unit->actor)->charaId == 0x44 ? 0x9C : 0x62;
            break;
        case 0x13:
            if (p) {
                if (bd) {
                    int a[4];
                    a[0] = 0x14;
                    a[1] = 0x17;
                    a[2] = 0x16;
                    a[3] = 0x19;
                    n = 4;
                    v = a[g.Next() % n];
                } else {
                    int a[4];
                    a[0] = 0x15;
                    a[1] = 0x18;
                    a[2] = 0x16;
                    a[3] = 0x19;
                    n = 4;
                    v = a[g.Next() % n];
                }
            } else
                v = Cn(g, 0x14, 0x15);
            break;
        case 0x14:
            if (p) {
                v = bd ? 0x1A : 0x1B;
            } else {
                if (id == CHARA_ELIZABETH) {
                    v = Cn(g, 0x1A, 0xB5);
                    break;
                }
                v = 0x1A;
            }
            break;
        case 0x15:
            v = 0x20;
            break;
        case 0x16:
            if (p) {
                if (bd) {
                    int a[2];
                    a[0] = 0x1C;
                    a[1] = 0x1E;
                    n = 2;
                    v = a[g.Next() % n];
                } else {
                    int a[2];
                    a[0] = 0x1D;
                    a[1] = 0x1F;
                    n = 2;
                    v = a[g.Next() % n];
                }
            } else {
                if (id == CHARA_ELIZABETH_PARTNER) {
                    v = Cn(g, 0x1C, 0x1D);
                    break;
                }
                v = 0x1C;
            }
            break;
        case 0x19:
            if (unit->kind == CHARA_ELIZABETH_PARTNER)
                v = 0x40;
            else if (bd) {
                int a[2];
                a[0] = 0x40;
                a[1] = 0x42;
                n = 2;
                v = a[g.Next() % n];
            } else if (unit->kind == CHARA_SABER && unit->master && unit->master->kind == 1) {
                int a[2];
                a[0] = 0x41;
                a[1] = 0x44;
                n = 2;
                v = a[g.Next() % n];
            } else {
                int a[2];
                a[0] = 0x41;
                a[1] = 0x43;
                n = 2;
                v = a[g.Next() % n];
            }
            break;
        case 0x1A:
            if (unit->kind == CHARA_ELIZABETH_PARTNER) {
                int a[4];
                a[0] = 0xB6;
                a[1] = 0xB7;
                a[2] = 0xB8;
                a[3] = 0xB9;
                n = 4;
                v = a[g.Next() % n];
            } else if (bd) {
                int a[2];
                a[0] = 0xB6;
                a[1] = 0xB7;
                n = 2;
                v = a[g.Next() % n];
            } else {
                int a[2];
                a[0] = 0xB8;
                a[1] = 0xB9;
                n = 2;
                v = a[g.Next() % n];
            }
            break;
        case 0x1B:
            if (unit->kind == CHARA_ELIZABETH_PARTNER) {
                int a[2];
                a[0] = 0xBA;
                a[1] = 0xBB;
                n = 2;
                v = a[g.Next() % n];
            } else
                v = bd ? 0xBA : 0xBB;
            break;
        }
        if (v != -1)
            r = CharaSound_PlayVoice(unit->kind, v, 0, 0x7F);
    }
    return r;
}
