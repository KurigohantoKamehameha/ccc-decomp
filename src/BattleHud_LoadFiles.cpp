#include "game/battle.h"
#include "game/layout.h"
#include "game/battle_hud.h"


struct LocalSurface { char p0[0x28]; int f28; char p2C[0xC]; int f38; char p3C[0x14]; };
struct BattleHudView : BattleHud { unsigned char *P7() { return f7CC; }     void Cz(int i) { *(i + f7CC) = 0; }     void Cl(int i) { f7CC[i] = 0; }     void Cm(int i) { f7D4[i] = 0.0f; f7CC[i] = 0; } };
extern "C" { int LayoutRes_Load(const char *, int, int); int ResTable_Add(const char *, int); int TexBank_Load(const char *, int, int); void FileBuf_Load(void *, const char *); void Layout_Setup(Layout *, int, int, int, int, int); void Layout_SetFlags(Layout *, int); int Layout_SetPartNamed(Layout *, const char *, int); void Layout_SetPartPriorityNamed(Layout *, const char *, int); void Layout_ShowPartNamed(Layout *, const char *, bool); void Surface_SetResource(LocalSurface *, int); void Layout_SetPriority(Layout *, int); void Layout_PlayMotion(Layout *, int, int, int); void Layout_Update(Layout *); int Layout_FindPartIndex(Layout *, int); int ServantSkill_Count(int, int); void Layout_ShowPart(Layout *, int, bool); void *memset(void *, int, unsigned int); int Battle_IsAutoBattle(void); void Layout_SetPart(Layout *, int, int); void MenuIndicator_Init(Layout *); void Layout_SetLayer(Layout *, int);
extern const char D_089B1714[1], D_089B171C[1], D_089B1728[1], D_089B1734[1], D_089B1780[1], D_089B178C[1], D_089B17F4[1], D_089B18E4[1], D_089B1928[1], D_089B1934[1], D_089B1958[1], D_089B1964[1], D_089B1974[1], D_089B1994[1], D_089B19BC[1], D_089B19DC[1], D_089B19FC[1], D_089B1A1C[1], D_089B1A3C[1], D_089B1A5C[1], D_089B1A80[1], D_089B1AA0[1], D_089B1AC0[1], D_089B1AE0[1], D_089B1B00[1], D_089B1B24[1], D_089B1B44[1], D_089B1B68[1], D_089B1B8C[1], D_089B1B9C[1], D_089B1BA8[1], D_089B1BB4[1], D_089B1BC0[1], D_089B1BD0[1], D_089B1BE0[1], D_089B1BF0[1], D_089B1C00[1], D_089B1C10[1], D_089B1C20[1], D_089B1C2C[1], D_089B1C38[1], D_089B1C44[1], D_089B1C50[1], D_089B1C5C[1], D_089B1C68[1], D_089B1C74[1], D_089B1C84[1], D_089B1C94[1], D_089B1CA4[1], D_089B1CB4[1], D_089B1CC4[1], D_089B1CD4[1], D_089B1CE4[1], D_089B1CF4[1], D_089B1D04[1], D_089B1D14[1], D_089B1D24[1], D_089B1D34[1], D_089B1D44[1], D_089B1D50[1], D_089B1D5C[1], D_089B1D68[1], D_089B1D78[1], D_089B1D84[1], D_089B1D90[1], D_089B1D9C[1], D_089B1DA8[1], D_089B1DB4[1], D_089B1DB8[1], D_089B1DBC[1], D_089B1DCC[1];
extern int g_BattleHudCmdPartNames[5], g_BattleHudCmdParts[5], g_LayoutHidden, g_ResultSe; }
extern "C" void BattleHud_LoadFiles(BattleHudView *s)
{
    LayoutRes_Load(D_089B1974, 0x7D0, 1);
    LayoutRes_Load(D_089B1994, 0x7D1, 1);
    LayoutRes_Load(D_089B19BC, 0x7D2, 1);
    LayoutRes_Load(D_089B19DC, 0x7D3, 1);
    LayoutRes_Load(D_089B19FC, 0x7D5, 1);
    LayoutRes_Load(D_089B1A1C, 0x7D6, 1);
    LayoutRes_Load(D_089B1A3C, 0x7D7, 1);
    LayoutRes_Load(D_089B1A5C, 0x7DB, 1);
    LayoutRes_Load(D_089B1A80, 0x7DC, 1);
    LayoutRes_Load(D_089B1AA0, 0x7DD, 1);
    ResTable_Add(D_089B1AC0, 0x7D0);
    TexBank_Load(D_089B1AE0, 0x1F4, 0);
    TexBank_Load(D_089B1B00, 0x1F9, 0);
    FileBuf_Load(s->f710, D_089B1B24);
    Battle *b = Battle_Get();
    if (b && b->fBC > 0)
    {
        LayoutRes_Load(D_089B1B44, 0x7D8, 1);
        TexBank_Load(D_089B1B68, 0x1F6, 0);
    }
    Layout_Setup(&s->l0, 0x7D0, 0x7D0, 0x1F4, 1, 1);
    Layout_Setup(&s->l60, 0x7D1, 0x7D0, 0x1F4, 1, 1);
    Layout_Setup(&s->lC0[0], 0x7D2, 0x7D0, 0x1F4, 1, 1);
    Layout_Setup(&s->lC0[1], 0x7D3, 0x7D0, 0x1F4, 1, 1);
    Layout_Setup(&s->l1E0, 0x7D5, 0x7D0, 0x1F4, 1, 1);
    Layout_Setup(&s->l240[0], 0x7D6, 0x7D0, 0x1F4, 1, 1);
    Layout_Setup(&s->l240[1], 0x7D7, 0x7D0, 0x1F4, 1, 1);
    Layout_Setup(&s->l3C0, 0x7DB, 0x7D0, 0x1F9, 1, 1);
    Layout_Setup(&s->l420, 0x7DC, 0x7D0, 0x1F4, 1, 1);
    Layout_SetFlags(&s->l420, g_LayoutHidden);
    Layout_Setup(&s->l480, 0x7DD, 0x7D0, 0x1F4, 1, 1);
    Layout_SetFlags(&s->l480, g_LayoutHidden);
    Layout_SetPartNamed(&s->l60, D_089B17F4, 0x1340011);
    Layout_SetPartPriorityNamed(&s->l0, D_089B1B8C, 13);
    Layout_SetPartPriorityNamed(&s->l0, D_089B1B9C, 14);
    Layout_SetPartPriorityNamed(&s->l0, D_089B1BA8, 14);
    Layout_SetPartPriorityNamed(&s->l0, D_089B1BB4, 14);
    Layout_SetPartPriorityNamed(&s->l0, D_089B1BC0, 8);
    Layout_SetPartPriorityNamed(&s->l0, D_089B1BD0, 8);
    Layout_SetPartPriorityNamed(&s->l0, D_089B1BE0, 8);
    Layout_SetPartPriorityNamed(&s->l0, D_089B1BF0, 8);
    Layout_SetPartPriorityNamed(&s->l0, D_089B1C00, 8);
    Layout_SetPartPriorityNamed(&s->l0, D_089B1C10, 8);
    Layout_SetPartPriorityNamed(&s->l0, D_089B1C20, 8);
    Layout_SetPartPriorityNamed(&s->l0, D_089B1C2C, 8);
    Layout_SetPartPriorityNamed(&s->l0, D_089B1C38, 8);
    Layout_SetPartPriorityNamed(&s->l0, D_089B1C44, 8);
    Layout_SetPartPriorityNamed(&s->l0, D_089B1C50, 8);
    Layout_SetPartPriorityNamed(&s->l0, D_089B1C5C, 8);
    Layout_SetPartPriorityNamed(&s->l0, D_089B1C68, 7);
    Layout_ShowPartNamed(&s->l480, D_089B1780, false);
    Layout_ShowPartNamed(&s->l480, D_089B178C, false);
    Layout_ShowPartNamed(&s->l480, D_089B1928, false);
    Layout_ShowPartNamed(&s->l480, D_089B1934, false);
    Layout_ShowPartNamed(&s->l480, D_089B1958, false);
    Layout_ShowPartNamed(&s->l480, D_089B1964, false);
    for (int xi = 0; xi < 2; xi++)
    {
        LocalSurface *p = (LocalSurface *)&s->f4E0[xi];
        p->f28 = 7;
        p->f38 = 1;
        Surface_SetResource(p, 0x1F40096);
    }
    if (b && b->fBC > 0)
    {
        Layout_Setup(&s->l300, 0x7D8, 0x7D0, 0x1F6, 1, 1);
        Layout_SetPriority(&s->l300, 13);
        Layout_PlayMotion(&s->l300, 9, 1, 0);
        Layout_Update(&s->l300);
    }
    Layout_PlayMotion(&s->l60, 6, 1, 0);
    Layout_Update(&s->l60);
    for (int xi = 0; xi < 5; xi++)
        g_BattleHudCmdParts[xi] = Layout_FindPartIndex(&s->l0, g_BattleHudCmdPartNames[xi]);
    s->f740 = -1;
    s->f71C = 0;
    s->f814 = 0;
    s->f745 = 0;
    s->f744 = 0;
    int xi = 0;
    while (xi < 5)
    {
        s->f7CC[xi] = 0;
        s->f7D4[xi] = 0.0f;
        xi++;
    }
    s->f7EC = 0;
    s->f748 = 0;
    s->f85C = -1;
    s->f90C = -1;
    s->f910 = 0;
    s->f83C = 0;
    s->fAD4 = 0;
    s->fAD8 = -1;
    s->fADC = 1;
    s->fAD0 = 0;
    s->f86C = -1;
    s->f870 = ServantSkill_Count(0, 0);
    s->f874 = 0;
    Layout_ShowPart(&s->l0, g_BattleHudCmdParts[0], false);
    Layout_ShowPart(&s->l0, g_BattleHudCmdParts[1], false);
    Layout_ShowPart(&s->l0, g_BattleHudCmdParts[2], false);
    s->f81C = 0;
    s->f818 = 0;
    s->f838 = 0;
    s->f88C = -1;
    s->f890 = 0;
    s->f894 = -1;
    for (int xi = 0; xi < 2; xi++)
    {
        memset(&s->f74C[xi], 0, 32);
        memset(&s->f78C[xi], 0, 32);
        s->f898[xi].b = -1;
        s->f898[xi].a = -1;
        s->f898[xi].c = 0;
        s->f898[xi].d = -1;
        s->f898[xi].e = 0;
        s->f8F0[xi].id = -1;
        s->f8F0[xi].state = 0;
        s->f8F0[xi].time = 0;
    }
    for (int xi = 0; xi < 6; xi++)
    {
        s->f8C0[xi].on = 0;
        s->f8C0[xi].time = 0;
    }
    Layout_ShowPart(&s->l0, 0x26, Battle_IsAutoBattle() == 0);
    Layout_SetPartNamed(&s->l0, D_089B1C74, 0x134000C);
    Layout_SetPartNamed(&s->l0, D_089B1B8C, 0x134000C);
    Layout_SetPartNamed(&s->l0, D_089B1C84, 0x1F4001D);
    Layout_SetPartNamed(&s->l0, D_089B1C94, 0x1F4001D);
    Layout_SetPartNamed(&s->l0, D_089B1CA4, 0x1F4001D);
    Layout_SetPartNamed(&s->l0, D_089B1CB4, 0x1F4001D);
    Layout_SetPartNamed(&s->l0, D_089B1CC4, 0x1F4001D);
    Layout_SetPartNamed(&s->l0, D_089B1CD4, 0x1F4001D);
    Layout_SetPartNamed(&s->l0, D_089B1CE4, 0x1F4001E);
    Layout_SetPartNamed(&s->l0, D_089B1CF4, 0x1F4001E);
    Layout_SetPartNamed(&s->l0, D_089B1D04, 0x1F4001E);
    Layout_SetPartNamed(&s->l0, D_089B1D14, 0x1F4001E);
    Layout_SetPartNamed(&s->l0, D_089B1D24, 0x1F4001E);
    Layout_SetPartNamed(&s->l0, D_089B1D34, 0x1F4001E);
    Layout_SetPartNamed(&s->l0, D_089B1D44, -1);
    Layout_SetPartNamed(&s->l0, D_089B1D50, -1);
    Layout_SetPartNamed(&s->l0, D_089B1D5C, -1);
    Layout_SetPartNamed(&s->l0, D_089B1D68, -1);
    Layout_SetPartNamed(&s->l0, D_089B1D78, -1);
    Layout_SetPartNamed(&s->l0, D_089B1D84, -1);
    Layout_SetPartNamed(&s->l0, D_089B1D90, -1);
    Layout_SetPartNamed(&s->l0, D_089B1D9C, -1);
    Layout_SetPartNamed(&s->l0, D_089B1DA8, 0x134000C);
    Layout_SetPartNamed(&s->l60, D_089B1DB4, -1);
    Layout_SetPartNamed(&s->l60, D_089B1714, -1);
    Layout_SetPartNamed(&s->l60, D_089B171C, -1);
    Layout_SetPartNamed(&s->l60, D_089B1734, -1);
    Layout_SetPartNamed(&s->l60, D_089B1DB8, -1);
    Layout_SetPartNamed(&s->l60, D_089B1728, -1);
    Layout_SetPartNamed(&s->l60, D_089B18E4, 0x134000C);
    Layout_SetPartNamed(&s->l60, D_089B1C74, 0x134000C);
    Layout_SetPartNamed(&s->l60, D_089B1DBC, 0x134000C);
    Layout_SetPartNamed(&s->l60, D_089B1DCC, 0x1090000);
    Layout_SetPart(&s->l1E0, 3, 0x134000C);
    Layout_SetPartNamed(&s->l480, D_089B1DA8, 0x134000C);
    MenuIndicator_Init(&s->l920);
    Layout_SetLayer(&s->l920, 0);
    Layout_SetPriority(&s->l920, 15);
    g_ResultSe = -1;
    s->fAE0 = 0;
}
