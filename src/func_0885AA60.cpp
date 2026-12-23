#include "game/battle_unit.h"
#include "game/battle.h"
#include "game/layout.h"
struct Chara { char p[0x14]; int id; char q[0x1B78]; int skin; };


inline BattleUnit *At(BattleUnit **u, int i) { if (i < 0 || i >= 4) return 0; return u[i]; }
struct S { char p[0x360]; Layout layout; char pad3C0[0x54C]; int f90C; bool f910; };
struct Ids { int v[2]; Ids() { for (int i = 0; i < 2; i++) v[i] = -1; } };
extern "C" {
bool func_0883CAD0(void);
int sprintf(char *, const char *, ...);
void LayoutRes_Load(char *, int, int);
void ResTable_Add(char *, int);
void TexBank_Load(char *, int, int);
void Layout_Setup(Layout *, int, int, int, int, int);
void Layout_SetPartNamed(Layout *, const char *, int);
void Layout_ShowPartNamed(Layout *, const char *, bool);
void Layout_PlayMotion(Layout *, int, int, int);
void func_088559A4(int, int *);
void func_088599D0(int, int, int, int, int *, int *, int *, const char **);
extern const char D_089B1884[1], D_089B18A4[1], D_089B18C4[1], D_089B18E4[1], D_089B18F4[1], D_089B18FC[1], D_089B180C[1], D_089B1904[1], D_089B1910[1], D_089B191C[1];
}
inline bool Ready(int k) { bool r = false; switch (k) { case 0: case 4: case 5: case 7: case 8: case 10: r = true; break; } return r; }
extern "C" bool func_0885AA60(S *s)
{
    Battle *b = Battle_Get();
    if (!b) return false;
    bool ok = false; switch (b->f400) { case 0: case 4: case 5: case 7: case 8: case 10: ok = true; break; }  if (!ok || s->f910) return true;
    if (!func_0883CAD0()) return false;
    char path[256];
    sprintf(path, D_089B1884); LayoutRes_Load(path, 0x7DA, 1);
    sprintf(path, D_089B18A4); ResTable_Add(path, 0x7D2);
    sprintf(path, D_089B18C4); TexBank_Load(path, 0x1F8, 0);
    Layout_Setup(&s->layout, 0x7DA, 0x7D2, 0x1F8, 1, 1);
    Layout_SetPartNamed(&s->layout, D_089B18E4, 0x134000C);
    if (s->f90C != -1) Layout_PlayMotion(&s->layout, s->f90C, 1, 0);
    int ids[2]; for (int i = 0; i < 2; i++) ids[i] = -1;
    int id = -1;
    BattleUnit *u0 = At(b->units, 0); Chara *ch; if (u0 && (ch = ((Chara *)u0->actor))) id = ch->id;
    func_088559A4(id, ids);
    if (ids[0] != -1) Layout_SetPartNamed(&s->layout, D_089B18F4, ids[0]);
    BattleUnit *u3 = At(b->units, 3);
    int a = -1, as = -1;

    if (u3 && ((Chara *)u3->actor)) { a = ((Chara *)u3->actor)->id; as = ((Chara *)u3->actor)->skin; }
    BattleUnit *u1 = At(b->units, 1); int c = -1, cs = -1;
    if (u1 && ((Chara *)u1->actor)) { c = ((Chara *)u1->actor)->id; cs = ((Chara *)u1->actor)->skin; }
    int o1 = -1, o2 = -1, o3 = -1;
    const char *n = 0;
    func_088599D0(a, c, as, cs, &o1, &o2, &o3, &n);
    if (ids[0] != -1) {
        const char *name = n ? n : D_089B18FC;
        Layout_SetPartNamed(&s->layout, D_089B180C, o1);
        Layout_SetPartNamed(&s->layout, name, o2);
        Layout_SetPartNamed(&s->layout, D_089B1904, o3);
        Layout_SetPartNamed(&s->layout, D_089B1910, o3);
        Layout_SetPartNamed(&s->layout, D_089B191C, o3);
        if (n) Layout_ShowPartNamed(&s->layout, D_089B18FC, false);
        else Layout_ShowPartNamed(&s->layout, D_089B18FC, true);
    }
    s->f910 = true;
    return true;
}
