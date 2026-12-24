#include "game/battle_unit.h"
#include "game/battle.h"
#include "game/battle_hud.h"
extern "C" {
extern unsigned char g_FoeSkill10Used;
int Chara_GetSkill(struct Actor *, int, int, int);
struct Battle;
void Battle_StartSkill(Battle *, int, int);
const char *ChaData_Text0(int);
const char *ChaData_Text1(int);
int strcmp(const char *, const char *);
void Flag_Split(unsigned, int *, int *);
void BattleUnit_DeleteEffects(void *, int);
}

struct BattleUnitView : BattleUnit {
    void Done()
    {
        stunTurns = 0;
        BattleUnit_DeleteEffects(this, 4);
    }

    void Clear(int j)
    {
        int word, bit;
        Flag_Split(j, &word, &bit);
        effects[0].flags[word] &= ~(1 << bit);
        effectTurns[0][j] = 0;
        effectAmounts[0][j] = 0;
        effectTypes[0][j] = 0;
        effectIds[0][j] = 0;
    }
};

struct BattleHudView : BattleHud {
    void Set(int i)
    {
        logSlots[i].b = -1;
        logSlots[i].c = 0;
        logSlots[i].d = 2;
    }

    HudSlot *At(int i)
    {
        HudSlot *s = logSlots;
        s += i;
        return s;
    }

    void Reset()
    {
        for (int i = 0; i < 2; i++) {
            if (logSlots[i].d != -1 && logSlots[i].a != -1)
                Set(i);
        }
    }
};

struct Units {
    BattleUnitView *me, *foe, *c, *d;
};

extern "C" {
void BattleHud_SetHelpText(BattleHudView *, const char *, int);
void BattleUnit_StartAction(BattleUnitView *, int);

void Battle_StartFoeSkill10(Battle *battle)
{
    g_FoeSkill10Used = 1;
    Units *u = ((Units *)battle->units);
    int id = Chara_GetSkill(u->foe->actor, 10, 1, 0);
    if (id != -1) {
        Battle_StartSkill(g_Battle, 1, id);
        int diff = strcmp(ChaData_Text0(id), ChaData_Text1(id)) != 0;
        BattleHud_SetHelpText(((BattleHudView *)battle->hud), ChaData_Text1(id), diff);
        for (int i = 0; i < 2; i++) {
            if (((BattleHudView *)battle->hud)->At(i)->d != -1 && ((BattleHudView *)battle->hud)->At(i)->a != -1)
                ((BattleHudView *)battle->hud)->Set(i);
        }
        BattleUnit_StartAction(u->me, 0);
        u->me->Clear(0x18);
        u->me->Clear(0x16);
        u->foe->Done();
    }
}
}
