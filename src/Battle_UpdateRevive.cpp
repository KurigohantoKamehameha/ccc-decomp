#include "game/battle_unit.h"
#include "game/battle.h"
struct V { float x, y, z; int w; V() {} V(float a, float b, float c) : x(a), y(b), z(c) {} V(const V &o) : x(o.x), y(o.y), z(o.z) {} } __attribute__((aligned(16)));
struct Hit { int frame, source, sound, bone, effect, addsEffect, action; V v; unsigned char applies, mode; Hit() { action = -1; addsEffect = -1; effect = -1; bone = -1; frame = -1; source = 0; v = V(0.0f, 0.0f, 0.0f); applies = 1; mode = 0; sound = 100;  } };
extern "C" {
struct Hud;


extern void *g_Sound;
int Sound_IsStreamPlaying(void *, int);
int BattleUnit_IsActionDone(BattleUnit *);
int Chara_GetMaxHp(int);
void BattleHud_ShowRecovery(Hud *, int, int, int, int, int, int, int);
void Chara_SetHp(int, int);
void BattleUnit_StartAction(BattleUnit *, int);
void BattleUnit_StartHitEffect(BattleUnit *, Hit);
int Battle_HasSupportAction(Battle *);
void Battle_StartSupportAction(Battle *);
void Battle_StartExtraAttack(Battle *);
int Battle_HasFoeSkill10(Battle *);
void Battle_StartFoeSkill10(Battle *);
int Battle_IsHouguFieldOver(Battle *);
void Battle_StartHouguFieldEnd(Battle *);
int Battle_NextAction(Battle *);
inline BattleUnit *At(BattleUnit **u, int i) { if (i < 0 || i >= 4) return 0; return u[i]; }
int Battle_UpdateRevive(Battle *battle)
{
    int res = 0;
    int n = 0;
    if (battle->revived[0] && battle->revived[1]) {
        if (!Sound_IsStreamPlaying(g_Sound, 1))
            n = 4;
    } else {
        for (int i = 0; i < 4; i++) {
            bool has = At(battle->units, i) != 0;
            if (has) {
                BattleUnit *u = At(battle->units, i);
                if (u->state == 6 && battle->revived[i]) {
                    if (BattleUnit_IsActionDone(u)) {
                        BattleUnit_StartAction(u, 7);
                        int dmg = (int)((float)(Chara_GetMaxHp(((int)u->actor)) * battle->reviveHpPercent[i]) / 100.0f);
                        BattleHud_ShowRecovery(((Hud *)g_Battle->hud), u->side, dmg, -1, 12, 0, 0, 0);
                        Chara_SetHp(((int)u->actor), dmg);
                        Hit hit;
                        int act = 0;
                        if (u->kind == 0x16)
                            act = 4;
                        hit.bone = act;
                        hit.effect = 0x103401E;
                        BattleUnit_StartHitEffect(u, hit);
                    }
                } else if (u->state != 7)
                    n++;
            } else
                n++;
        }
    }
    if (n >= 4) {
        battle->stateFlags &= ~0x20;
        battle->revived[1] = 0;
        battle->revived[0] = 0;
        if (Battle_HasSupportAction(battle)) {
            battle->stateFlags |= 8;
            Battle_StartSupportAction(battle);
        } else if (battle->extraAttacker != -1)
            Battle_StartExtraAttack(battle);
        else if (Battle_HasFoeSkill10(battle)) {
            battle->stateFlags |= 0x40;
            Battle_StartFoeSkill10(battle);
        } else if (Battle_IsHouguFieldOver(battle)) {
            battle->stateFlags |= 0x10;
            Battle_StartHouguFieldEnd(battle);
        } else if (battle->stateFlags & 0x100) {
            battle->stateFlags &= ~0x100;
            battle->stateFlags |= 1;
        } else
            res = Battle_NextAction(battle);
    }
    return res;
}
}
