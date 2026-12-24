#include "game/battle_unit.h"
#include "game/battle.h"
extern "C" {
int rand(void);
struct Rng { unsigned int s; Rng() : s(rand()) {} unsigned short next() { s = s * 0x343FD + 0x269EC3; return (s >> 16) & 0x7FFF; } };

extern void *g_Sound;
extern int g_BattleStartVoices[1][2];
int Flag_Get(int);
int Battle_GetPairVoice(Battle *, int);
void Sound_PlayVoice(void *, int, bool, bool, void *, int);
int Chara_GetKind(int);
int Story_IsEarly(void);
float Chara_GetHpPercent(int);
int func_08821E40(int);
void CharaSound_PlayVoice(int, int, void *, int);
inline BattleUnit *At(BattleUnit **u, int i) { if (i < 0 || i >= 4) return 0; return u[i]; }
inline bool Has(BattleUnit **u, int i) { bool r = At(u, i) != 0; return r; }
inline int Pick(Rng &r, const int *t, int k) { int n = k; return t[r.next() % n]; }
struct T { int kind[2]; int type[2]; };
inline int Sp(int k) { if (k == 0x11 || k == 0x12 || k == 0x13 || k == 0x14) return 1; return 0; }
void Battle_PlayStartVoice(Battle *battle, int who)
{
    battle->startVoice = -1;
    if (who == 0 && Flag_Get(0x41))
        return;
    int k = Battle_GetPairVoice(battle, who);
    if (k != -1) {
        battle->startVoice = k;
        int z = 0;
        int id = g_BattleStartVoices[k][who];
        Sound_PlayVoice(g_Sound, id, 1, z, 0, 0x7F);
    } else {
        T t;
        BattleUnit *u;
        struct T *w = &t;
        for (int i = 0; i < 2; i++) {
            if (Has(battle->units, i)) {
                u = At(battle->units, i);
                t.kind[i] = u->kind;
                u = At(battle->units, i);
                t.type[i] = Chara_GetKind(((int)u->actor));
            } else {
                t.kind[i] = -1;
                t.type[i] = -1;
            }
        }
        int sp = Sp(t.kind[0]);
        BattleUnit **us = battle->units;
        Rng r;
        if (sp || t.kind[0] == 0x26 || t.kind[0] == 0x1E || t.kind[0] == 0x1F) {
            BattleUnit *m;
            BattleUnit *tgt = 0;
            int line = -1;
            if (who == 0) {
                int q = Story_IsEarly();
                if (!(Chara_GetHpPercent(((int)us[0]->actor)) < 30.0f)) {
                    tgt = us[0];
                    int kd = t.kind[0];
                    if (kd == 0x26) {
                        int a[2] = { 0x6A, 0x6B };
                        line = Pick(r, a, 2);
                    } else if (kd == 0x1E || kd == 0x1F)
                        line = 0x6A;
                    else if (q) {
                        int a[3] = { 0x6A, 0x6B, 0x6C };
                        line = Pick(r, a, 3);
                    } else {
                        int a[3] = { 0x6D, 0x6E, 0x6F };
                        line = Pick(r, a, 3);
                    }
                }
            } else if (t.type[1] == 1 && !func_08821E40(t.kind[1])) {
                line = 0x6A;
                if (battle->flags & 8)
                    tgt = us[1];
                else if (us[1]->master) {
                    tgt = r.next() % 2 == 0 ? us[1] : us[1]->master;
                } else
                    tgt = us[1];
            } else if (t.kind[1] == 0x65) {
                m = us[1];
                if (((int *)m)[2])
                    tgt = m->master;
            }
            if (tgt && line != -1) {
                battle->startVoice = 5;
                CharaSound_PlayVoice(tgt->kind, line, 0, 0x7F);
            }
        }
    }
}
}
