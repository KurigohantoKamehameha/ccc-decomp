#include "game/battle.h"
#include "game/rng.h"

struct Group {
    unsigned int flags[3];
};

struct CmdRow {
    int v[67];
};

struct Cmds {
    CmdRow c[2];

    int Get(int i, int j)
    {
        const Cmds *t = this;
        return t->c[i].v[j];
    }
};

struct Units {
    BattleUnit *u[4];

    BattleUnit *At2(int i)
    {
        if (i < 0 || i >= 4)
            return 0;
        BattleUnit **p = u;
        p += i;
        return *p;
    }

    BattleUnit *At(int i)
    {
        Units *t = this;
        if (i < 0 || i >= 4)
            return 0;
        return t->u[i];
    }
};

extern "C" {

int Chara_GetKind(void *);
int BattleCmd_MatchesFilter(int, int);
void Flag_Split(unsigned, int *, int *);
int Chara_GetAilmentResist(void *);
int Chara_GetEffectResist2(void *);
int Chara_GetEffectResist3(void *);
int Chara_GetEffectResist4(void *);
int Chara_GetEffectResist5(void *);
int Chara_GetLuck(void *);
int BattleUnit_GetDamageCut(BattleUnit *);
int BattleUnit_AddEffect(BattleUnit *, int, int, int, int, int, int, int);
extern void *g_Sound;
void Sound_PlaySeIndex(void *, int, int, int, int, int);
}

inline bool HasAt(Group *g, int i, int j)
{
    int word, bit;
    Flag_Split(j, &word, &bit);
    return (g[i].flags[word] & (1 << bit)) != 0;
}

inline bool Has0(Group *g, int j)
{
    int word, bit;
    Flag_Split(j, &word, &bit);
    unsigned int *p = &g->flags[word];
    int b = bit;
    return (*p & (1 << b)) != 0;
}

inline bool AnyAt(Group *g, int j)
{
    int n = 0;
    for (int i = 0; i < 7; i++)
        if (HasAt(g, i, j))
            n++;
    return n > 0;
}

inline int Clamp(const int &v, const int &lo, const int &hi)
{
    return v < lo ? lo : hi < v ? hi : v;
}

inline bool Bit(BattleUnit *u, unsigned int m)
{
    return (u->ailmentFlags & m) != 0;
}

inline BattleUnit *At(Units *p, int i)
{
    if (i < 0 || i >= 4)
        return 0;
    return p->u[i];
}

inline BattleUnit *AtP(BattleUnit **p, int i)
{
    return i < 0 || i >= 4 ? 0 : p[i];
}

inline float Boost(int n)
{
    return ((float)(n * n) + 100.0f) / 100.0f;
}

inline int Resist(BattleUnit *u, int k)
{
    int r = 0;
    switch (k) {
    case 1:
        r = Chara_GetAilmentResist(u->actor);
        break;
    case 2:
        r = Chara_GetEffectResist2(u->actor);
        break;
    case 3:
        r = Chara_GetEffectResist3(u->actor);
        break;
    case 4:
        r = Chara_GetEffectResist4(u->actor);
        break;
    case 5: {
        int x = Chara_GetEffectResist5(u->actor);
        if (x == 1)
            r = 0;
        else
            r = 255;
        break;
    }
    }
    return r;
}

extern "C" int BattleUnit_TryAddEffect(
    BattleUnit *unit, int kind, int power, int cmd, int a4, int turns, int a6, int side, bool snd)
{
    if (kind > 0 || kind < 0x3A) {
        Battle *b = Battle_Get();
        if (b && Chara_GetKind(unit->actor)) {
            int pct = 0, grp = 0, res = 0, stat = 0;
            BattleUnit *t = AtP((*(Units *)b->units).u, side);
            bool immune = false;
            switch (kind) {
            case 0x34:
                grp = 1;
                pct = power;
                stat = 1;
                break;
            case 1:
                if (!(Bit(unit, 0x40)))
                    pct = power;
                else
                    immune = true;
                grp = 1;
                stat = 1;
                break;
            case 2:
                if (!(Bit(unit, 0x40) || (unit->ailmentFlags & 1)))
                    pct = power;
                else
                    immune = true;
                grp = 1;
                stat = 1;
                break;
            case 0x2F:
                if (!(Bit(unit, 0x40) || (unit->ailmentFlags & 1) || Bit(unit, 2)))
                    pct = power;
                else
                    immune = true;
                grp = 1;
                stat = 1;
                break;
            case 3:
                if (!(Bit(unit, 0x40) || (unit->ailmentFlags & 1) || Bit(unit, 2) || Bit(unit, 0x20)))
                    pct = power;
                else
                    immune = true;
                grp = 1;
                stat = 1;
                break;
            case 4:
                if (!(Bit(unit, 0x40) || (unit->ailmentFlags & 1) || Bit(unit, 2) || Bit(unit, 0x20) || Bit(unit, 4)))
                    pct = power;
                else
                    immune = true;
                grp = 1;
                stat = 1;
                break;
            case 5:
            case 6:
            case 7:
            case 8:
                if (BattleCmd_MatchesFilter(cmd, (*(Cmds *)b->side).Get(unit->side, b->actionIdx))) {
                    pct = power;
                    grp = 2;
                    stat = 1;
                } else
                    immune = true;
                break;
            case 9:
                if (BattleCmd_MatchesFilter(cmd, (*(Cmds *)b->side).Get(unit->side, b->actionIdx))) {
                    if (unit->stunTurns > 0)
                        immune = true;
                    else if (unit->stunTurns < turns) {
                        pct = power;
                        grp = 3;
                    } else
                        immune = true;
                    stat = 1;
                } else
                    immune = true;
                break;
            case 0xA:
                pct = power;
                grp = 5;
                break;
            case 0xB:
            case 0xC:
            case 0xD:
            case 0xE:
            case 0xF:
            case 0x14:
            case 0x15:
            case 0x17:
            case 0x18:
            case 0x19:
            case 0x1A:
            case 0x1B:
            case 0x1C:
            case 0x1D:
            case 0x1E:
            case 0x1F:
            case 0x20:
            case 0x21:
            case 0x22:
            case 0x23:
            case 0x24:
            case 0x25:
            case 0x26:
            case 0x27:
            case 0x31:
            case 0x32:
            case 0x33:
            case 0x35:
            case 0x36:
            case 0x38:
                res = 1;
                break;
            case 0x10:
            case 0x11:
            case 0x12:
            case 0x13:
            case 0x16:
                if (BattleCmd_MatchesFilter(cmd, (*(Cmds *)b->side).Get(unit->side, b->actionIdx))) {
                    pct = power;
                    grp = 4;
                    stat = 1;
                } else
                    immune = true;
                break;
            }
            if (pct > 0 && !immune && Has0(((Group *)unit->effects), 0x1F)) {
                res = 0;
                t->hitFlags |= 0x8000;
            } else if (pct > 0 && !immune) {
                int lv = Resist(unit, grp);
                if (lv >= 255) {
                    res = 0;
                    t->hitFlags |= 0x10000;
                } else if (lv <= 0 || pct >= 255)
                    res = 1;
                else {
                    pct = (int)((float)pct * (256.0f - (float)lv) / ((float)Chara_GetLuck(unit->actor) + 256.0f));
                    pct = Clamp(pct, 0, 100);
                    int rate = pct;
                    if (stat) {
                        if (unit->state == 8)
                            rate = (int)((float)pct * 0.5f);
                        if (AnyAt(((Group *)unit->effects), 0x16) || AnyAt(((Group *)unit->effects), 0x17)) {
                            float k = (256.0f - (float)BattleUnit_GetDamageCut(unit)) / 256.0f;
                            rate = (int)((float)rate * k);
                        }
                    }
                    if (t->kind == 0x12) {
                        float f = (float)rate;
                        float k = Boost(t->chargeLevel);
                        rate = (int)(f * k);
                    };
                    Rng g;
                    res = rate >= g.Next() % 100;
                }
            }
            if (res) {
                int r = BattleUnit_AddEffect(unit, kind, power, cmd, a4, turns, a6, side);
                if (r && snd) {
                    bool play = false;
                    switch (kind) {
                    case 0x34:
                        break;
                    case 1:
                        t->hitFlags |= 0x100;
                        play = true;
                        break;
                    case 2:
                        t->hitFlags |= 8;
                        play = true;
                        break;
                    case 0x2F:
                        play = true;
                        break;
                    case 3:
                        t->hitFlags |= 0x80;
                        play = true;
                        break;
                    case 4:
                        t->hitFlags |= 0x40;
                        play = true;
                        break;
                    case 5:
                    case 6:
                    case 7:
                    case 8:
                        t->hitFlags |= 0x200;
                        play = true;
                        break;
                    case 9:
                        t->hitFlags |= 0x400;
                        play = true;
                        break;
                    case 0xA:
                        t->hitFlags |= 0x10;
                        break;
                    case 0xB:
                    case 0xC:
                    case 0xD:
                    case 0xE:
                    case 0xF:
                    case 0x14:
                    case 0x15:
                    case 0x1C:
                        t->hitFlags |= 0x800;
                        break;
                    case 0x10:
                    case 0x11:
                    case 0x12:
                    case 0x13:
                    case 0x16:
                        t->hitFlags |= 0x20;
                        play = true;
                        break;
                    case 0x17:
                    case 0x18:
                    case 0x19:
                    case 0x1A:
                    case 0x1B:
                    case 0x1D:
                    case 0x1E:
                    case 0x1F:
                    case 0x21:
                    case 0x22:
                    case 0x31:
                    case 0x32:
                    case 0x33:
                        t->hitFlags |= 0x1000;
                        break;
                    }
                    if (play) {
                        int p = 0;
                        Sound_PlaySeIndex(g_Sound, 0x23, p, 0, 0x7F, 0x40);
                    }
                }
                return r;
            }
        }
    }
    return 0;
}
