#include "game/battle_unit.h"
#include "game/battle.h"
extern "C" {
extern unsigned char D_08A28460;
int func_088285D0(struct Actor *, int, int, int);
struct Battle;
void func_0883E224(Battle *, int, int);
const char *ChaData_Text0(int);
const char *ChaData_Text1(int);
int strcmp(const char *, const char *);
void Flag_Split(unsigned, int *, int *);
void func_08843434(void *, int);
}
struct BattleUnitView : BattleUnit {
    void Done() { f17C = 0; func_08843434(this, 4); }
    void Clear(int j) { int word, bit; Flag_Split(j, &word, &bit); effects[0].flags[word] &= ~(1 << bit); effectTurns[0][j] = 0; effectAmounts[0][j] = 0; effectTypes[0][j] = 0; effectIds[0][j] = 0; }
};

struct Slot { int a, b, c, d, e; };
struct Hud { char p[0x898]; Slot slots[2];
    void Set(int i) { slots[i].b = -1; slots[i].c = 0; slots[i].d = 2; }
    Slot *At(int i) { Slot *s = slots; s += i; return s; }
    void Reset() { for (int i = 0; i < 2; i++) { if (slots[i].d != -1 && slots[i].a != -1) Set(i); } } };
struct Units { BattleUnitView *me, *foe, *c, *d; };

extern "C" {
void func_08857ABC(Hud *, const char *, int);
void func_08841760(BattleUnitView *, int);
void func_08838AFC(Battle *b)
{
    D_08A28460 = 1;
    Units *u = ((Units *)b->units);
    int id = func_088285D0(u->foe->actor, 10, 1, 0);
    if (id != -1) {
        func_0883E224(g_Battle, 1, id);
        int diff = strcmp(ChaData_Text0(id), ChaData_Text1(id)) != 0;
        func_08857ABC(((Hud *)b->hud), ChaData_Text1(id), diff);
        for (int i = 0; i < 2; i++) {
            if (((Hud *)b->hud)->At(i)->d != -1 && ((Hud *)b->hud)->At(i)->a != -1)
                ((Hud *)b->hud)->Set(i);
        }
        func_08841760(u->me, 0);
        u->me->Clear(0x18);
        u->me->Clear(0x16);
        u->foe->Done();
    }
}
}
