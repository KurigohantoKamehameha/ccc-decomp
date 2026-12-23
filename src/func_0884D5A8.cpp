#include "game/battle_unit.h"
#include "game/battle.h"
#include "game/layout.h"
#include "game/battle_hud.h"
extern "C" {

struct BattleHudView : BattleHud { void Show(bool on, int kind, int part); bool Neg() const { return f720 < 0; } };
extern const char D_089B1428[1], D_089B1434[1];
int Chara_GetSkill(int, int, bool, int);
void func_0883E224(Battle *, int, int);
char *ChaData_Text0(int);
char *ChaData_Text1(int);
int strcmp(const char *, const char *);
void func_08857ABC(BattleHudView *, char *, int);
void func_08841760(BattleUnit *, int);
void func_08843434(BattleUnit *, int);
void func_08856834(int *, bool, int, int);
void Layout_ShowPartNamed(void *, const char *, bool);
void Layout_SetPartNamed(void *, const char *, int);
inline void BattleHudView::Show(bool on, int kind, int part) { func_08856834(&f720, on, kind, part); }
}
inline void Bar(BattleHudView *h, bool k, int i, int p) { func_08856834(&h->f720, k, i, p); }
inline void Bar(BattleHudView *h, int i, int p) { func_08856834(&h->f720, 1, i, p); }
extern "C" {
void func_0884D5A8(Battle *b)
{
    BattleUnit **units = b->units;
    int id = Chara_GetSkill(((int)units[1]->actor), 10, 1, 0);
    if (id != -1) {
        func_0883E224(g_Battle, 1, id);
        int diff = 0 != strcmp(ChaData_Text0(id), ChaData_Text1(id));
        func_08857ABC(((BattleHudView *)b->hud), ChaData_Text1(id), diff);
    }
    func_08841760(units[0], 0);
    BattleUnit *u = units[0];
    u->f17C = 0;
    func_08843434(u, 4);
    u = units[1];
    u->f17C = 0;
    func_08843434(u, 4);
    BattleHudView *hud = ((BattleHudView *)b->hud);
    if (hud && hud->f720 < 0) {
        int kind = b->f454;
        bool on = 1;
        func_08856834(&hud->f720, on, kind, 0x1F400C9);
        if (kind == 0) {
            Layout_ShowPartNamed(&((BattleHudView *)b->hud)->l480, D_089B1428, 1);
            Layout_ShowPartNamed(&((BattleHudView *)b->hud)->l480, D_089B1434, 0);
            Layout_SetPartNamed(&((BattleHudView *)b->hud)->l480, D_089B1428, ((BattleHudView *)b->hud)->f728);
        } else if (kind == 1) {
            Layout_ShowPartNamed(&((BattleHudView *)b->hud)->l480, D_089B1434, 1);
            Layout_ShowPartNamed(&((BattleHudView *)b->hud)->l480, D_089B1428, 0);
            Layout_SetPartNamed(&((BattleHudView *)b->hud)->l480, D_089B1434, ((BattleHudView *)b->hud)->f728);
        }
    }
}
}
