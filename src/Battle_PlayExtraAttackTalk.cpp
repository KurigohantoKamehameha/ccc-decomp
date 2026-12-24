#include "game/battle_unit.h"

extern "C" {
int rand(void);
struct Rng { unsigned int s; Rng() : s(rand()) {} unsigned short next() { s = s * 0x343FD + 0x269EC3; return (s >> 16) & 0x7FFF; } };

int Chara_GetKind(struct Actor *);
int func_08821E40(int);
int BattleUnit_IsServant(BattleUnit *);
void BattleUnit_PlayVoice(BattleUnit *, int, void *);
struct T { int kind[2]; int type[2]; };
void Battle_PlayExtraAttackTalk(int act, int who, BattleUnit *self, BattleUnit *other)
{
    if (self && other) {
        T z_t;
        T *w2 = &z_t;
        int o = who == 0;
        w2->kind[who] = self->kind;
        w2->kind[o] = other->kind;
        w2->type[who] = Chara_GetKind(self->actor);
        w2->type[o] = Chara_GetKind(other->actor);
        BattleUnit *tgt = 0;
        int msg = -1;
        if (z_t.type[0] == 1 && !func_08821E40(z_t.kind[0])) {
            Rng er;
            if (who == 0) {
                int sel = -1;
                if (z_t.type[1] == 1) {
                    if (act == 2 && er.next() % 2 == 0)
                        sel = 0;
                    else if (other->master) {
                        if (BattleUnit_IsServant(other))
                            sel = er.next() % 2 + 1;
                        else {
                            sel = 1;
                        }
                    } else if (BattleUnit_IsServant(other))
                        sel = 2;
                } else if (z_t.kind[1] == 0x65 && other->master) {
                    int x = 0;
                    if (act != 2 || er.next() % 2)
                        x = 1;
                    sel = x;
                } else if (act == 2)
                    sel = 0;
                if (sel == 0) {
                    tgt = self;
                    msg = 10;
                } else if (sel == 1 || sel == 2) {
                    tgt = other;
                    if (sel == 1)
                        tgt = other->master;
                    msg = act == 1 ? 11 : 12;
                }
            } else if (who == 1) {
                int sel;
                if (z_t.type[1] == 1) {
                    if (self->master) {
                        sel = (BattleUnit_IsServant(self)) ? er.next() % 2 : 0;
                    } else {
                        sel = 0;
                    }
                } else {
                    sel = 0;
                    if (z_t.kind[1] == 0x65 && other->master)
                        sel = 1;
                }
                if (sel == 0) {
                    tgt = other;
                    msg = act == 1 ? 11 : 12;
                } else if (sel == 1) {
                    tgt = self->master;
                    msg = act == 1 ? 0x17 : 0x18;
                }
            }
        }
        if (tgt && msg != -1)
            BattleUnit_PlayVoice(tgt, msg, 0);
    }
}
}
