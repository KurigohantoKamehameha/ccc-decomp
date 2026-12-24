#include "game/layout.h"
#include "game/item_param.h"
#include "game/vec_copy.h"
#include "game/part_id.h"

inline unsigned int Rgba(int r, int g, int b, int a)
{
    return (a << 24) | (b << 16) | (g << 8) | r;
}

struct Surface {
    Pos2 pos;
    char p10[0x10];
    int c;
    int layer, priority;
    char p2C[8];
    unsigned int flags;
    int enabled;
    char p3C[0x14];

    void SetPos(const Pos2 &p) { pos = p; }

    void SetF28(int a) { priority = a; }

    void On() { enabled = 1; }

    void Or(unsigned int m) { flags |= m; }

    void Alpha(int a) { c = (a << 24) | (((c >> 16) & 0xFF) << 16) | (((c >> 8) & 0xFF) << 8) | (c & 0xFF); }
};

struct Args {
    int page, cur;
    int c, d;
    int tab;
    int f14;
    unsigned char started;
    bool initialized;

    Args(const Args &o)
        : page(o.page), cur(o.cur), c(o.c), d(o.d), tab(o.tab), f14(o.f14), started(o.started),
          initialized(o.initialized)
    {
    }
};

struct Phase {
    char p[0x10];
    int phase;
    Args args;
};

struct Scroll {
    char p[0x90];
};

struct List {
    int a, b, c;
};

struct Chunk {
    char p[0x14];
};

struct S {
    char p[0x50];
    Layout l50;
    Surface sB0[5], s240[2], s2E0[2], s380[2], s420[6], s600[6], s7E0[2];
    char indicator[0x60];
    List cursor;
    Phase t;
    Chunk text;
    Scroll scrollBar;
    char dialog[0x130];
    int helpTab, savedScroll, savedRow, repeatDelay;
};

struct Handler {
    int a, b, c;
};

extern "C" {
extern const char *D_08A29364, *g_EquipMenuEqpColonPart, *g_EquipFontParts[13];
extern const PartId D_089B51E4[13];
extern int g_EquipMenuPartsReady;
extern const unsigned int g_SurfaceHidden;
extern const Handler Equip_Unload_method;
void Layout_Setup(Layout *, int, int, int, int, int);
void Layout_SetFlags(Layout *, const char *);
void Layout_SetPartOffset(Layout *, int, const Pos2 *);
int Layout_SetPartNamed(Layout *, const char *, int);
void Layout_ShowPartImageNamed(Layout *, const char *, unsigned char);
void MenuIndicator_Init(void *);
void Surface_SetResource(Surface *, int);
void ScrollBar_SetAdditive(Scroll *);
void EquipMenu_UpdateTab(S *);
void Layout_PlayMotion(Layout *, int, int, int);
void EquipMenu_SetParam(Phase *, const Args *);
void Task_SetPhase(Phase *, int);
int Layout_IsMotionStop(Layout *);
int MenuInput_IsCirclePressed(int);
void ListCursor_Reset(List *);
int MenuInput_IsTrianglePressed(int);
int Equip_GetSlot0(void);
void Equip_ClearSlot0(void);
int Equip_GetSlot1(void);
void Equip_ClearSlot1(void);
void Se_Play(int);
int MenuInput_IsSquarePressed(int);
int MenuInput_IsCrossPressed(int);
int MenuInput_SelectUpDown(int *, int, int, int);
void EquipMenu_BindMotionParts(S *);
void Task_SetState(Phase *, const Handler *, int);
void Layout_GetFrame(Layout *);
int Layout_IsMotionStopAt(Layout *, int);
void Layout_ResetParts(Layout *);
void Layout_SkipToEnd(Layout *);
void EquipMenu_HideIcons(S *);
int Equip_CountOwnedValid(void);
void ScrollBar_SetupEx(Scroll *, float, float, unsigned int, unsigned int, float, int, int);
int PopupDialog_IsOpen(void *);
int Equip_ListOwned(EquipEntry *, int, int);
int Equip_IsEquipped(EquipEntry *);
int Equip_IsSlot0Locked(void);
void *Chunk_Find(Chunk *, int);
void PopupDialog_SetText(void *, void *, int);
int Equip_TrySetSlot0(EquipEntry *);
int Equip_IsSlot1Locked(void);
int Equip_TrySetSlot1(EquipEntry *);
int Equip_IsSame(EquipEntry *, int);
void MenuInput_ScrollList(int *, int *, int, int);
int ListCursor_Update(List *, int, int, bool *);
void ScrollBar_ToTop(Scroll *);
void ScrollBar_ScrollDown(Scroll *, int);
void ScrollBar_ToEnd(Scroll *);
void ScrollBar_ScrollUp(Scroll *, int);
}

extern "C" void EquipMenu_UpdateMain(S *menu)
{
    switch (menu->t.phase) {
    case 0: {
        Args p = menu->t.args;
        p.c = menu->savedScroll;
        p.d = menu->savedRow;
        if (!p.initialized) {
            Layout_Setup(&menu->l50, 0x413, 0x413, 0x132, 1, 1);
            Layout_SetFlags(&menu->l50, D_08A29364);
            Pos2 v(0.0f, -2.0f);
            Layout_SetPartOffset(&menu->l50, 0x2A, &v);
            for (unsigned int i = 0; i < 13; i++)
                Layout_SetPartNamed(&menu->l50, D_089B51E4[i].name, D_089B51E4[i].id);
            if (g_EquipMenuPartsReady == 0) {
                g_EquipMenuPartsReady = 1;
                g_EquipFontParts[12] = g_EquipMenuEqpColonPart;
            }
            for (unsigned int i = 0; i < 13; i++)
                Layout_ShowPartImageNamed(&menu->l50, g_EquipFontParts[i], 0);
            MenuIndicator_Init(menu->indicator);
            for (int i = 0; i < 5; i++) {
                Pos2 p0;
                p0.y = p0.x = 0.0f;
                menu->sB0[i].pos = p0;
                menu->sB0[i].SetF28(14);
                menu->sB0[i].Or(g_SurfaceHidden);
                Surface_SetResource(&menu->sB0[i], 0x1340044);
                menu->sB0[i].On();
            }
            for (int i = 0; i < 2; i++) {
                Pos2 p1;
                p1.y = p1.x = 0.0f;
                menu->s240[i].pos = p1;
                menu->s240[i].SetF28(14);
                Surface_SetResource(&menu->s240[i], 0x1340005);
                menu->s240[i].On();
                menu->s2E0[i].pos = p1;
                menu->s2E0[i].SetF28(15);
                Surface_SetResource(&menu->s2E0[i], 0x1340004);
                menu->s2E0[i].On();
            }
            for (int i = 0; i < 2; i++) {
                Surface &f = menu->s380[i];
                Pos2 p2;
                p2.y = p2.x = 0.0f;
                f.pos = p2;
                f.SetF28(14);
                Surface_SetResource(&menu->s380[i], 0x1340000);
                menu->s380[i].On();
            }
            for (int i = 0; i < 2; i++) {
                Pos2 p3;
                p3.y = p3.x = 0.0f;
                menu->s7E0[i].pos = p3;
                menu->s7E0[i].SetF28(14);
                menu->s7E0[i].Alpha(0);
                Surface_SetResource(&menu->s7E0[i], 0x134000E);
                menu->s7E0[i].On();
            }
            for (int i = 0; i < 6; i++) {
                Pos2 p4;
                p4.y = p4.x = 0.0f;
                menu->s420[i].pos = p4;
                menu->s420[i].SetF28(14);
                menu->s420[i].Or(g_SurfaceHidden);
                Surface_SetResource(&menu->s420[i], 0x1340005);
                menu->s420[i].On();
                menu->s600[i].pos = p4;
                menu->s600[i].SetF28(14);
                menu->s600[i].Or(g_SurfaceHidden);
                Surface_SetResource(&menu->s600[i], 0x1340004);
                menu->s600[i].On();
            }
            ScrollBar_SetAdditive(&menu->scrollBar);
            EquipMenu_UpdateTab(menu);
        }
        Layout_PlayMotion(&menu->l50, 0, 1, 0);
        p.initialized = true;
        EquipMenu_SetParam(&menu->t, &p);
        Task_SetPhase(&menu->t, 1);
        break;
    }
    case 1:
        if (Layout_IsMotionStop(&menu->l50) == 1)
            Task_SetPhase(&menu->t, 2);
        break;
    case 2:
        if (MenuInput_IsCirclePressed(3)) {
            Args p = menu->t.args;
            p.page = 0;
            p.cur = 0;
            EquipMenu_SetParam(&menu->t, &p);
            ListCursor_Reset(&menu->cursor);
            Task_SetPhase(&menu->t, 5);
        } else if (MenuInput_IsTrianglePressed(0)) {
            int se = 7;
            const Args *a = &menu->t.args;
            if (a->tab == 0 && Equip_GetSlot0()) {
                Equip_ClearSlot0();
                se = 5;
            } else if (a->tab == 1 && Equip_GetSlot1()) {
                Equip_ClearSlot1();
                se = 5;
            }
            Se_Play(se);
        } else if (MenuInput_IsSquarePressed(0)) {
            menu->helpTab = menu->helpTab == 0;
            EquipMenu_UpdateTab(menu);
            Se_Play(31);
        } else if (MenuInput_IsCrossPressed(0) == 1) {
            Se_Play(5);
            Task_SetPhase(&menu->t, 3);
        } else {
            Args p = menu->t.args;
            int tab = p.tab;
            if (MenuInput_SelectUpDown(&tab, 1, 0, 1) && tab != p.tab) {
                p.tab = tab;
                if (p.tab == 0)
                    Layout_PlayMotion(&menu->l50, 4, 1, 0);
                else
                    Layout_PlayMotion(&menu->l50, 3, 1, 0);
            }
            EquipMenu_SetParam(&menu->t, &p);
        }
        break;
    case 3:
        EquipMenu_BindMotionParts(menu);
        Layout_PlayMotion(&menu->l50, 6, 1, 0);
        Task_SetPhase(&menu->t, 4);
        break;
    case 4:
        if (Layout_IsMotionStop(&menu->l50))
            Task_SetState(&menu->t, &Equip_Unload_method, 0);
        break;
    case 5:
        EquipMenu_BindMotionParts(menu);
        Layout_PlayMotion(&menu->l50, 5, 1, 0);
        Task_SetPhase(&menu->t, 6);
        break;
    case 6:
        if (Layout_IsMotionStop(&menu->l50))
            Task_SetPhase(&menu->t, 9);
        break;
    case 7:
        EquipMenu_BindMotionParts(menu);
        Layout_PlayMotion(&menu->l50, 5, 1, 1);
        Task_SetPhase(&menu->t, 8);
        break;
    case 8:
        Layout_GetFrame(&menu->l50);
        if (Layout_IsMotionStopAt(&menu->l50, 5) == 1) {
            Layout_ResetParts(&menu->l50);
            Args p = menu->t.args;
            if (p.tab == 0)
                Layout_PlayMotion(&menu->l50, 4, 1, 0);
            else
                Layout_PlayMotion(&menu->l50, 3, 1, 0);
            Layout_SkipToEnd(&menu->l50);
            Task_SetPhase(&menu->t, 2);
        }
        break;
    case 9: {
        EquipMenu_BindMotionParts(menu);
        Layout_PlayMotion(&menu->l50, 1, 1, 0);
        Task_SetPhase(&menu->t, 10);
        EquipMenu_HideIcons(menu);
        float n = Equip_CountOwnedValid();
        ScrollBar_SetupEx(&menu->scrollBar, 105.0f, n * 23.0f, 0xFFBA8914, 0xFF252117, n, 1, 14);
        break;
    }
    case 10:
        if (Layout_IsMotionStop(&menu->l50))
            Task_SetPhase(&menu->t, 11);
        break;
    case 11:
        if (!PopupDialog_IsOpen(menu->dialog)) {
            if (MenuInput_IsCirclePressed(-1) == 1) {
                const Args *a = &menu->t.args;
                EquipEntry items[5];
                int n = Equip_ListOwned(items, 5, a->page);
                int se = 7;
                if (n > 0 && a->cur < n) {
                    EquipEntry *it = &items[a->cur];
                    if (!Equip_IsEquipped(it)) {
                        if (a->tab == 0) {
                            if (Equip_IsSlot0Locked()) {
                                void *c = Chunk_Find(&menu->text, 10);
                                if (c)
                                    PopupDialog_SetText(menu->dialog, c, 0);
                            } else if (Equip_TrySetSlot0(it)) {
                                se = 24;
                                Task_SetPhase(&menu->t, 12);
                            }
                        } else if (a->tab == 1) {
                            if (Equip_IsSlot1Locked()) {
                                void *c = Chunk_Find(&menu->text, 11);
                                if (c)
                                    PopupDialog_SetText(menu->dialog, c, 0);
                            } else if (Equip_TrySetSlot1(it)) {
                                se = 24;
                                Task_SetPhase(&menu->t, 12);
                            }
                        }
                    }
                }
                Se_Play(se);
            } else if (MenuInput_IsTrianglePressed(0)) {
                int se = 7;
                const Args *a = &menu->t.args;
                EquipEntry items[5];
                int n = Equip_ListOwned(items, 5, a->page);
                if (n > 0 && a->cur < n) {
                    EquipEntry *it = &items[a->cur];
                    int e0 = Equip_GetSlot0();
                    int e1 = Equip_GetSlot1();
                    if (Equip_IsSame(it, e0)) {
                        Equip_ClearSlot0();
                        se = 5;
                    } else if (Equip_IsSame(it, e1)) {
                        Equip_ClearSlot1();
                        se = 5;
                    }
                }
                Se_Play(se);
            } else if (MenuInput_IsSquarePressed(0)) {
                menu->helpTab = menu->helpTab == 0;
                EquipMenu_UpdateTab(menu);
                Se_Play(31);
            } else if (MenuInput_IsCrossPressed(1) == 1) {
                Task_SetPhase(&menu->t, 12);
            }
            {
                Args p = menu->t.args;
                int n = Equip_CountOwnedValid();
                int m = 5;
                if (n < 5)
                    m = n;
                if (m < 5) {
                    MenuInput_ScrollList(&p.page, &p.cur, n, m);
                } else {
                    bool wrap = false;
                    int r = ListCursor_Update(&menu->cursor, n, m, &wrap);
                    if (r) {
                        p.page = menu->cursor.a - menu->cursor.b;
                        p.cur = menu->cursor.b;
                        if (r == 2) {
                            if (wrap)
                                ScrollBar_ToTop(&menu->scrollBar);
                            else
                                ScrollBar_ScrollDown(&menu->scrollBar, 1);
                        } else if (r == 1) {
                            if (wrap)
                                ScrollBar_ToEnd(&menu->scrollBar);
                            else
                                ScrollBar_ScrollUp(&menu->scrollBar, 1);
                        }
                    }
                }
                EquipMenu_SetParam(&menu->t, &p);
            }
        }
        break;
    case 12:
        if (--menu->repeatDelay < 0) {
            Layout_PlayMotion(&menu->l50, 7, 1, 0);
            Task_SetPhase(&menu->t, 13);
            menu->repeatDelay = 4;
        }
        break;
    case 13:
        if (Layout_IsMotionStop(&menu->l50) == 1)
            Task_SetPhase(&menu->t, 7);
        break;
    }
}
