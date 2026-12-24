#define BATTLE_UNIT_ARRAY
#include "game/battle.h"
#include "game/actor.h"

struct BattleUnitView : BattleUnit {
    BattleUnitView *Sub() const { return (BattleUnitView *)master; }
};
struct W4 { int v; };
struct Bt { char pad0[0xA8]; W4 costumes; char padAC[0x4]; };
extern "C" { float Chara_GetHpPercent(Actor *); int Chara_GetKind(Actor *); unsigned char Story_IsEarly(void); int rand(void); void Battle_PlayVoice(Battle *, int, int); int Battle_IsHouguComing(void); int Battle_HadHouguCmd(int); int Battle_IsHouguForeseen(void); int Battle_CanUnitUseHougu(int); int Actor_CompareLevel(Actor *, Actor *);  int Flag_Get(int); void Sound_PlayVoice(void *, int, int, int, int, int); int func_08821E40(int); int Battle_GetInfoRank(Battle *, int, int, int); void BattleUnit_PlayVoice(BattleUnitView *, int, int); extern void *g_Sound; }
struct Rn { unsigned int s; Rn() : s(rand()) {} unsigned short Next() { s = s * 0x343FD + 0x269EC3; return (s >> 16) & 0x7FFF; } };
inline int Is4(int id) { if (id == 0x11 || id == 0x12 || id == 0x13 || id == 0x14) return 1; return 0; }
inline unsigned char Is5(int id) { int r = 0; if (id == 0x11 || id == 0x12 || id == 0x13 || id == 0x14 || id == 0x26) r = 1; return r; }
inline int Lv(int r, const unsigned char &w) { return r < 3 ? 0xF : w ? 0xE : 0xF; }
extern "C" void Battle_PlayTurnVoice(Battle *battle)
{
    int ids[2], x[2];
    unsigned char low[2];
    int kd[2];
    int v = -1;
    BattleUnitView *who = (BattleUnitView *)0;
    BattleUnitArray &l = battle->units;
    int arg = 0;
    for (int i = 0; i < 2; i++) {
        ids[i] = -1;
        x[i] = -1;
        low[i] = 0;
        kd[i] = -1;
        BattleUnitView *u = (BattleUnitView *)l.At(i);
        if (u) {
            ids[i] = u->kind;
            x[i] = u->actor->charaId;
            low[i] = Chara_GetHpPercent(u->actor) >= 50.0f;
            kd[i] = Chara_GetKind(u->actor);
        }
    }
    unsigned char pl = Is5(ids[0]);
    unsigned char bd = Story_IsEarly();
    bool has = l.u[1]->master != 0;
    int half = 0;
    Rn g;
    if (!pl)
        return;
    if (!battle->turn) {
        Battle_PlayVoice(battle, 0, 0);
        if (battle->startVoice != -1)
            return;
    }
    if (x[1] == 0x6E && !battle->turn)
        half = g.Next() % 2 == 0;
    char z = 0;
    if (x[1] == 0xFB && !battle->turn) {
        who = (BattleUnitView *)l.u[0];
        v = 0x2F;
    } else if (x[1] == 0x43 && !battle->turn) {
        who = (BattleUnitView *)l.u[0];
        v = 0x30;
    } else if ((x[1] == 0xF8 || x[1] == 0xFA) && !battle->turn) {
        who = (BattleUnitView *)l.u[0];
        v = 0x31;
    } else if (x[1] == 0xC2 && !battle->turn && ((BattleUnitView *)l.u[1])->Sub()) {
        who = (BattleUnitView *)((BattleUnitView *)l.u[1])->Sub();
        v = 0x34;
    } else if (half) {
        who = (BattleUnitView *)l.u[0];
        v = 0x33;
    } else if (Battle_IsHouguComing()) {
        who = (BattleUnitView *)l.u[1];
        v = 0x20;
    } else if (Battle_HadHouguCmd(1)) {
        who = (BattleUnitView *)l.u[1];
        v = 0x1F;
        battle->voiceFlags |= 0x10;
    } else if (Battle_IsHouguForeseen() && !(battle->voiceFlags & 4)) {
        who = (BattleUnitView *)l.u[0];
        v = 0x10;
        battle->voiceFlags |= 4;
    } else if (Battle_CanUnitUseHougu(0) && !(battle->voiceFlags & 8)) {
        who = (BattleUnitView *)l.u[0];
        v = 0x11;
        battle->voiceFlags |= 8;
    } else if (!battle->turn) {
        if (g.Next() % 3 != 0) {
            BattleUnitView *u = (BattleUnitView *)l.u[0];
            int vo = -1;
            int k = 0;
            if (u)
                k = Actor_CompareLevel(u->actor, l.u[1]->actor);
            Bt *b = (Bt *)Battle_Get();
            int mode = 0;
            if (b) {
                W4 *p = &b->costumes;
                mode = p->v;
            }
            if (u) {
                if (Is4(u->kind) && Flag_Get(0x41))
                    vo = -1;
                else if (ids[0] == 0x11) {
                    if (k == 0 && kd[1] != 1)
                        vo = 0x2E31;
                    else if (k == 2 && kd[1] != 1) {
                        int r = 0x2E33;
                        if (bd)
                            r = 0x2E32;
                        vo = r;
                    } else {
                        int e[2], a[2], b[3];
                        e[0] = -1;
                        e[1] = -1;
                        int n = 0;
                        if (mode == 1) {
                            e[0] = 0x2E34;
                            n = 1;
                        } else if (mode == 2) {
                            e[0] = 0x2E35;
                            n = 1;
                        } else if (mode == 3) {
                            e[0] = 0x2E36;
                            n = 1;
                        } else if (mode == 4) {
                            e[0] = 0x2E37;
                            e[1] = 0x2E38;
                            n = 2;
                        }
                        if (bd) {
                            a[0] = 0x2E2C;
                            a[1] = 0x2E2D;
                            int i = g.Next() % (n + 2);
                            int r;
                            if (i >= 2) {
                                i -= 2;
                                r = e[i];
                            } else
                                r = a[i];
                            vo = r;
                        } else {
                            b[0] = 0x2E2E;
                            b[1] = 0x2E2F;
                            b[2] = 0x2E30;
                            int i = g.Next() % (n + 3);
                            int r;
                            if (i >= 3) {
                                i -= 3;
                                r = e[i];
                            } else
                                r = b[i];
                            vo = r;
                        }
                    }
                } else if (ids[0] == 0x12) {
                    if (k == 0 && kd[1] != 1)
                        vo = 0x2F13;
                    else if (k == 2 && kd[1] != 1) {
                        int r = 0x2F15;
                        if (bd)
                            r = 0x2F14;
                        vo = r;
                    } else {
                        int e[2], a[2], b[3];
                        e[0] = -1;
                        e[1] = -1;
                        int n = 0;
                        if (mode == 1) {
                            e[0] = 0x2F16;
                            n = 1;
                        } else if (mode == 2) {
                            e[0] = 0x2F17;
                            n = 1;
                        } else if (mode == 3) {
                            e[0] = 0x2F18;
                            n = 1;
                        } else if (mode == 4) {
                            e[0] = 0x2F19;
                            n = 1;
                        }
                        if (bd) {
                            a[0] = 0x2F0E;
                            a[1] = 0x2F0F;
                            int i = g.Next() % (n + 2);
                            int r;
                            if (i >= 2) {
                                i -= 2;
                                r = e[i];
                            } else
                                r = a[i];
                            vo = r;
                        } else {
                            b[0] = 0x2F10;
                            b[1] = 0x2F11;
                            b[2] = 0x2F12;
                            int i = g.Next() % (n + 3);
                            int r;
                            if (i >= 3) {
                                i -= 3;
                                r = e[i];
                            } else
                                r = b[i];
                            vo = r;
                        }
                    }
                } else if (ids[0] == 0x13) {
                    if (k == 0 && kd[1] != 1)
                        vo = 0x2FEB;
                    else if (k == 2 && kd[1] != 1) {
                        int r = 0x2FED;
                        if (bd)
                            r = 0x2FEC;
                        vo = r;
                    } else {
                        int e[2], a[4], b[4];
                        e[0] = -1;
                        e[1] = -1;
                        int n = 0;
                        if (mode == 1) {
                            e[0] = 0x2FEE;
                            n = 1;
                        } else if (mode == 2) {
                            e[0] = 0x2FEF;
                            e[1] = 0x2FF0;
                            n = 2;
                        } else if (mode == 3) {
                            e[0] = 0x2FF1;
                            n = 1;
                        } else if (mode == 4) {
                            e[0] = 0x2FF2;
                            e[1] = 0x2FF3;
                            n = 2;
                        }
                        if (bd) {
                            a[0] = 0x2FE3;
                            a[1] = 0x2FE4;
                            a[2] = 0x2FE7;
                            a[3] = 0x2FE8;
                            int i = g.Next() % (n + 4);
                            int r;
                            if (i >= 4) {
                                i -= 4;
                                r = e[i];
                            } else
                                r = a[i];
                            vo = r;
                        } else {
                            b[0] = 0x2FE7;
                            b[1] = 0x2FE8;
                            b[2] = 0x2FE9;
                            b[3] = 0x2FEA;
                            int i = g.Next() % (n + 4);
                            int r;
                            if (i >= 4) {
                                i -= 4;
                                r = e[i];
                            } else
                                r = b[i];
                            vo = r;
                        }
                    }
                } else if (ids[0] == 0x14) {
                    if (k == 0 && kd[1] != 1)
                        vo = 0x3087;
                    else if (k == 2 && kd[1] != 1) {
                        int r = 0x3089;
                        if (bd)
                            r = 0x3088;
                        vo = r;
                    } else {
                        int e[2], a[2], b[2];
                        e[0] = -1;
                        e[1] = -1;
                        int n = 0;
                        if (mode == 1) {
                        } else if (mode == 2) {
                            e[0] = 0x308A;
                            n = 1;
                        } else if (mode == 3) {
                            e[0] = 0x308B;
                            e[1] = 0x308C;
                            n = 2;
                        } else if (mode == 4) {
                            e[0] = 0x308D;
                            e[1] = 0x308E;
                            n = 2;
                        }
                        if (bd) {
                            a[0] = 0x3083;
                            a[1] = 0x3084;
                            int i = g.Next() % (n + 2);
                            int r;
                            if (i >= 2) {
                                i -= 2;
                                r = e[i];
                            } else
                                r = a[i];
                            vo = r;
                        } else {
                            b[0] = 0x3085;
                            b[1] = 0x3086;
                            int i = g.Next() % (n + 2);
                            int r;
                            if (i >= 2) {
                                i -= 2;
                                r = e[i];
                            } else
                                r = b[i];
                            vo = r;
                        }
                    }
                }
            }
            if (vo != -1) {
                Sound_PlayVoice(g_Sound, vo, 1, z, 0, 0x7F);
            }
        }
        return;
    } else if (kd[1] == 1 && !func_08821E40(ids[1])) {
        int w = -1;
        if (8 & battle->flags) {
            if (low[1] && !(battle->voiceFlags & 1)) {
                w = 0;
                battle->voiceFlags |= 1;
            } else if (!low[1] && !(battle->voiceFlags & 2)) {
                w = 1;
                battle->voiceFlags |= 2;
                arg = 0;
            }
        }
        if (w != -1) {
            who = (BattleUnitView *)l.u[1];
            if (w == 0)
                v = 0x1D;
            else if (w == 1)
                v = 0x1E;
        } else if (g.Next() % 2 == 0) {
            who = (BattleUnitView *)l.u[0];
            v = Lv(Battle_GetInfoRank(battle, 1, 3, 1), low[0]);
        } else {
            v = low[1] ? 0xE : 0xF;
            if (has) {
                if ((g.Next() % 2) == 0)
                    who = (BattleUnitView *)l.u[1];
                else
                    who = (BattleUnitView *)l.u[1]->master;
            } else
                who = (BattleUnitView *)l.u[1];
        }
    } else {
        int self = 1;
        if (ids[1] == 0x65 && has) {
            if (g.Next() % 2 == 0)
                self = 1;
            else {
                self = 0;
                int t = 0xF;
                if (low[1])
                    t = 0xE;
                BattleUnitView *h = (BattleUnitView *)l.u[1];
                who = (BattleUnitView *)h->master;
                v = t;
            }
        }
        if (self) {
            who = (BattleUnitView *)l.u[0];
            v = low[0] ? 0xE : 0xF;
        }
    }
    if (who && v != -1) {
        if (Is4(who->kind) && Flag_Get(0x41))
            return;
        BattleUnit_PlayVoice(who, v, arg);
    }
}
