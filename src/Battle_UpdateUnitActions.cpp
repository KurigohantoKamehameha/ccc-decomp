#include "game/battle.h"
#include "game/battle_unit.h"
struct Ls { BattleUnit *u[4]; BattleUnit *At(int i) const { if (i < 0 || i >= 4) return 0; return u[i]; } };

struct T { int a, b, c; };
struct Ar { int v[11]; int At(int i) const { return v[i]; } };

struct Mg;
extern "C" { extern Mg *g_Camera; void List_ClearNoFail_0899F058(int *); void List_ClearNoFail_0899F0B8(int *); void List_ClearNoFail_0899F178(int *); void List_ClearNoFail_0899F298(int *); void List_ClearNoFail_0899F2F8(int *); void List_ClearNoFail_0899F358(int *); void List_ClearNoFail_0899F3B8(int *); void List_ClearNoFail_0899F5F8(int *); void List_ClearNoFail_0899F658(int *); void List_ClearNoFail_0899F6B8(int *); void List_ClearNoFail_0899F7D8(int *); void List_ClearNoFail_0899F598(int *); void List_ClearNoFail_0899F238(int *); void List_ClearNoFail_0899F898(int *); void List_ClearNoFail_0899F8F8(int *); void List_ClearNoFail_0899F958(int *); void List_ClearNoFail_0899F9B8(int *); void List_ClearNoFail_0899FA18(int *); int Battle_StartUnitAction(Battle *, int, int); void BattleUnit_UpdateScript(BattleUnit *); void BattleUnit_ClearEvents(BattleUnit *, int); int BattleUnit_IsActionDone(BattleUnit *); void BattleHud_SetHelpText(struct BattleHud *, int, int); bool Battle_CheckDown(Battle *, bool); int BattleCmd_GetHitKind(int); void Battle_PrepareUnitHit(Battle *, int, int, int); void BattleUnit_ShowDamageNumber(BattleUnit *, int, int, int, int);
int Battle_SetUnitAction(Battle *, int, int, bool, bool, bool); void BattleUnit_ReactToHit(BattleUnit *); int BattleUnit_IsTurning(BattleUnit *); void GameCamera_StartKeyShot(Mg *, int); int Battle_IsThirdInChain(Battle *, int); int BattleEffect_GetFieldSlot(void); int Battle_HasRevive(Battle *); void Battle_StartRevive(Battle *); void Battle_StartExtraAttack(Battle *); int Battle_HasFoeSkill10(Battle *); void Battle_StartFoeSkill10(Battle *); int Battle_IsHouguFieldOver(Battle *); void Battle_StartHouguFieldEnd(Battle *); int Battle_NextAction(Battle *); }
inline void Kill(BattleUnit *u) { List_ClearNoFail_0899F058(&u->cameraEvents); List_ClearNoFail_0899F0B8(&u->events11DC); List_ClearNoFail_0899F178(&u->events11E8); List_ClearNoFail_0899F298(&u->events11F4); List_ClearNoFail_0899F2F8(&u->events11F8); List_ClearNoFail_0899F358(&u->events11FC); List_ClearNoFail_0899F3B8(&u->events1200); List_ClearNoFail_0899F5F8(&u->events1218); List_ClearNoFail_0899F658(&u->events121C); List_ClearNoFail_0899F6B8(&u->events1220); List_ClearNoFail_0899F7D8(&u->events122C); List_ClearNoFail_0899F598(&u->events1214); List_ClearNoFail_0899F238(&u->effectEvents); List_ClearNoFail_0899F898(&u->events1234); List_ClearNoFail_0899F8F8(&u->events1238); List_ClearNoFail_0899F958(&u->events123C); List_ClearNoFail_0899F9B8(&u->textEvents); List_ClearNoFail_0899FA18(&u->events1244); }
inline bool Pos(int v) { return v > 0; }
extern "C" int Battle_UpdateUnitActions(Battle *s)
{
    int res = 0; bool b5 = 0; bool b4 = 0;
    for (int i = 0; i < 2; i++) {
        int fl = s->unitFlags[i];
        if (fl & 4) continue;
        BattleUnit *u = Battle_UnitAt(s->units, i); BattleUnit *t = u->foe;
        if (u->f17C > 0) { s->unitFlags[i] = fl | 4; continue; }
        if (s->helpKinds[i]) s->helpKinds[i]--;
        if (fl & 0x400) { if (s->helpKinds[i] <= 0) { s->unitFlags[i] = fl & ~0x400; s->unitFlags[i] |= 4; } }
        else if (fl & 0x200) {
            if (s->helpKinds[i] < 2) {
                if (((Ar *)s->actions)->At(s->actionIdx) == 0xB || ((Ar *)s->actions)->At(s->actionIdx) == 0xC) {
                    Battle_StartUnitAction(s, i, 0); s->unitFlags[i] &= ~0x200; u->condFlags |= 0x10; BattleUnit_UpdateScript(u); s->unitFlags[i] |= 1;
                } else {
                    BattleUnit_ClearEvents(t, 0); Battle_StartUnitAction(s, i, 0); s->unitFlags[i] &= ~0x200; u->condFlags |= 0x10; BattleUnit_UpdateScript(u); s->unitFlags[i] |= 1;
                }
            }
        } else if (fl & 0x40) { if (s->helpKinds[i] <= 0) { s->unitFlags[i] = fl & ~0x40; s->unitFlags[i] |= 4; b5 = 1; } }
        else if (fl & 0x80) {
            if (BattleUnit_IsActionDone(t)) {
                BattleHud_SetHelpText(s->hud, 0, 0);
                if (!Battle_CheckDown(s, 1)) {
                    s->unitFlags[i] &= ~0x80;
                    BattleUnit *a = Battle_UnitAt(s->units, i); a->condFlags |= 0x10;
                    if (Battle_StartUnitAction(s, i, 0)) {
                        int v = BattleCmd_GetHitKind(s->side[i].cmd[s->actionIdx]);
                        s->side[i].skillUsed[s->actionIdx] = 1; s->side[i].chainCount++; s->side[i].chainPos++;
                        Battle_PrepareUnitHit(s, i, v, s->side[i].chainPos);
                        s->f3E4[i].f0 = 1; s->f3E4[i].f4 = 1; s->f3E4[i].f8 = -1;
                    } else s->side[i].skillUsed[s->actionIdx] = 1;
                } else b4 = true;
            }
        } else if (u->f113C & 1) s->unitFlags[i] = fl | 4;
        else if (fl & 0x20) {
            bool k = 0;
            if (!(fl & 8)) if (!(fl & 0x100)) if (s->helpKinds[i] == 8) { k = 1; BattleUnit_ShowDamageNumber(t, 0xC, 0, 0, 0); Kill(t); t->condFlags &= ~0x10; }
            if (s->helpKinds[i] <= 0) {
                if (!(s->unitFlags[i] & 8)) {
                    if (s->unitFlags[i] & 0x100) s->unitFlags[i] |= 1;
                    else if (!Battle_CheckDown(s, 1)) {
                        int a = 9;
                        switch ((s->side[i].chainPos - 1) % 3) { case 0: a = 9; break; case 1: a = 0xA; break; case 2: a = 0xB; break; }
                        Battle_SetUnitAction(s, i, a, 1, 1, 1); Battle_PrepareUnitHit(s, i, 1, s->side[i].chainPos);
                    } else b4 = true;
                }
                s->unitFlags[i] &= ~0x20;
            }
            if (k) BattleUnit_ReactToHit(u);
        } else { int e2; int e1 = fl & 1; if (!e1 && (e2 = fl & 2, !e2) && s->helpKinds[i] <= 0) {
            if (Battle_StartUnitAction(s, i, 0)) { int v = BattleCmd_GetHitKind(s->side[i].cmd[s->actionIdx]); Battle_PrepareUnitHit(s, i, v, s->side[i].chainPos); }
        } else if ((fl & 2) || (fl & 1)) { if (BattleUnit_IsActionDone(u)) s->unitFlags[i] |= 4; } }
    }
    int n = 0; BattleUnit *a;
    if (!(s->f3CC & 1) && !(s->f3CC & 2)) for (int i = 0; i < 2; i++) if ((s->unitFlags[i] & 4) && !BattleUnit_IsTurning(Battle_UnitAt(s->units, i)) && (a = Battle_UnitAt(s->units, i), !Pos(a->f128))) n++;
    int go = 0; if (n >= 2 || b4 || s->winFlags) go = 1; if (go) {
        BattleHud_SetHelpText(s->hud, 0, 0);
        if (b5) GameCamera_StartKeyShot(g_Camera, Battle_UnitAt(s->units, 0)->kind);
        if (!Battle_CheckDown(s, 0)) {
            s->stateFlags &= ~2; s->extraAttacker = -1;
            for (int j = 0; j < 2; j++) if (Battle_IsThirdInChain(s, j)) { s->extraAttacker = j; break; }
            int k = BattleEffect_GetFieldSlot();
            if (s->actionIdx + 1 >= 6 && (k == 1 || k == 2)) s->houguFieldTurns--;
            if (Battle_HasRevive(s)) { s->stateFlags |= 0x20; Battle_StartRevive(s); }
            else if (s->extraAttacker != -1) Battle_StartExtraAttack(s);
            else if (Battle_HasFoeSkill10(s)) { s->stateFlags |= 0x40; Battle_StartFoeSkill10(s); }
            else if (Battle_IsHouguFieldOver(s)) { s->stateFlags |= 0x10; Battle_StartHouguFieldEnd(s); }
            else res = Battle_NextAction(s);
        }
    }
    return res;
}
