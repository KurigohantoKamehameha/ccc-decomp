#include "game/battle_unit.h"
#include "game/battle.h"
extern "C" {

struct Hud;

int Chara_GetMaxHp(int);
void BattleHud_ShowRecovery(Hud *, int, int, int, int, int, int, int);
void Chara_SetHp(int, int);
void BattleUnit_PlayVoice(BattleUnit *, int, int);
void BattleUnit_StartAction(BattleUnit *, int);
}
struct V { float x, y, z; int w; V() {} V(float a, float b, float c) : x(a), y(b), z(c) {} V(const V &o) : x(o.x), y(o.y), z(o.z) {} } __attribute__((aligned(16)));
struct Hit { int f0, f4, f8, fC, f10, f14, f18; V v; unsigned char b30, b31; Hit() { f18 = -1; f14 = -1; f0 = -1; f4 = 0; v = V(0.0f, 0.0f, 0.0f); b30 = 1; b31 = 0; f8 = 100; fC = 0; f10 = 0x103401E; } };
extern "C" void BattleUnit_StartHitEffect(BattleUnit *, Hit);
inline BattleUnit *At(BattleUnit **u, int i) { if (i < 0 || i >= 4) return 0; return u[i]; }
extern "C" void Battle_StartRevive(Battle *battle)
{
    BattleUnit **units = battle->units;
    if (battle->revived[0] && battle->revived[1]) {
        for (int i = 0; i < 2; i++) {
            BattleUnit *u = At(units, i);
            int dmg = (int)((float)(Chara_GetMaxHp(((int)u->actor)) * battle->reviveHpPercent[i]) / 100.0f);
            BattleHud_ShowRecovery(((Hud *)g_Battle->hud), u->side, dmg, -1, 12, 0, 0, 0);
            Chara_SetHp(((int)u->actor), dmg);
            Hit hit;
            BattleUnit_StartHitEffect(u, hit);
            if (i == 0)
                BattleUnit_PlayVoice(u, 0x15, 0);
        }
    } else {
        for (int i = 0; i < 2; i++)
            if (battle->revived[i])
                BattleUnit_StartAction(At(units, i), 6);
    }
}
