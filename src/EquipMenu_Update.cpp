#include "game/layout.h"
#include "game/item_param.h"
#include "game/vec_copy.h"

union Color {
    struct {
        unsigned char r, g, b, a;
    };

    int v;
};

inline int Pack(int r, int g, int b, int a)
{
    return (a << 24) | (r << 16) | (g << 8) | b;
}

struct Surface {
    Pos2 pos;
    char p[0x10];
    Color col;
    int layer, priority, image, f30, flags, enabled;
    char q[0x14];

    void SetAlpha(const Color &c)
    {
        int v = col.v;
        col.v = (((c.v >> 24) & 0xFF) << 24) | (((v >> 16) & 0xFF) << 16) | (((v >> 8) & 0xFF) << 8) | (v & 0xFF);
    }

    void SetA(int a) { col.v = Pack((col.v >> 16) & 0xFF, (col.v >> 8) & 0xFF, col.v & 0xFF, a); }

    void SetIf(int on, const Color &c)
    {
        int v = col.v;
        int r = ((v >> 16) & 0xFF) << 16, g = ((v >> 8) & 0xFF) << 8, b = v & 0xFF;
        if (on) {
            int a = ((c.v >> 24) & 0xFF) << 24;
            a |= r;
            a |= g;
            a |= b;
            col.v = a;
        } else {
            int a = 0;
            a |= r;
            a |= g;
            a |= b;
            col.v = a;
        }
    }

    void SetIf2(bool on, const Color &c)
    {
        int v = col.v;
        int a = 0;
        if (on)
            a = (c.v >> 24) & 0xFF;
        col.v = (a << 24) | (((v >> 16) & 0xFF) << 16) | (((v >> 8) & 0xFF) << 8) | (v & 0xFF);
    }

    void SetB(int c)
    {
        int v = col.v;
        int a = ((c >> 24) & 0xFF) << 24;
        a |= ((v >> 16) & 0xFF) << 16;
        a |= ((v >> 8) & 0xFF) << 8;
        a |= v & 0xFF;
        col.v = a;
    }

    void SetC(Color c)
    {
        int v = col.v;
        int a = ((c.v >> 24) & 0xFF) << 24;
        a |= ((v >> 16) & 0xFF) << 16;
        a |= ((v >> 8) & 0xFF) << 8;
        a |= v & 0xFF;
        col.v = a;
    }

    void D1(const Color &c)
    {
        int a = (c.v >> 24) & 0xFF;
        int v = col.v;
        col.v = (a << 24) | (((v >> 16) & 0xFF) << 16) | (((v >> 8) & 0xFF) << 8) | (v & 0xFF);
    }

    void D2(Color c)
    {
        int v = col.v;
        col.v = (((c.v >> 24) & 0xFF) << 24) | (((v >> 16) & 0xFF) << 16) | (((v >> 8) & 0xFF) << 8) | (v & 0xFF);
    }

    void D3(int c)
    {
        int v = col.v;
        col.v = (((c >> 24) & 0xFF) << 24) | (((v >> 16) & 0xFF) << 16) | (((v >> 8) & 0xFF) << 8) | (v & 0xFF);
    }

    void D4(int a)
    {
        int v = col.v;
        int r = ((a & 0xFF) << 24);
        r |= ((v >> 16) & 0xFF) << 16;
        r |= ((v >> 8) & 0xFF) << 8;
        r |= v & 0xFF;
        col.v = r;
    }

    void D5(int a)
    {
        col.v = ((a & 0xFF) << 24) | (((col.v >> 16) & 0xFF) << 16) | (((col.v >> 8) & 0xFF) << 8) | (col.v & 0xFF);
    }

    void D6(const Color &c) { D4(c.v >> 24); }

    void D7(const Color &c) { D5(c.v >> 24); }

    void D8(const Color &c)
    {
        int v = col.v;
        Color t = c;
        col.v = (((t.v >> 24) & 0xFF) << 24) | (((v >> 16) & 0xFF) << 16) | (((v >> 8) & 0xFF) << 8) | (v & 0xFF);
    }

    void SetAlphaI(int a)
    {
        int v = col.v;
        col.v = ((a & 0xFF) << 24) | (((v >> 16) & 0xFF) << 16) | (((v >> 8) & 0xFF) << 8) | (v & 0xFF);
    }
};

struct Cur {
    int scroll, row, startScroll, startRow, slot;
};

struct S {
    char p[0x50];
    char l50[0x60];
    Surface surf[25];
    char l880[0x6C];
    char state[0x14];
    Cur cur;
    char q[0x1C];
    char scrollBar[0x90];
    char dialog[0x140];
    bool finished;
};

extern "C" {
void EquipMenu_CallState(void *, S *);
int EquipMenu_IsSecondListSelected(S *);
extern const char *g_EquipMenuShar32x3210Part, *g_EquipMenuCsl01Part, *g_EquipMenuShar32x3203Part,
    *g_EquipMenuSharCsr00Part, *g_EquipMenuEquipIcon01Part, *g_EquipMenuEquipIcon02Part, *g_EquipMenuCodeIcon00Part,
    *g_EquipMenuEqpColonPart, *g_EquipMenuSharX00Part, *g_EquipMenuScrollbarPart;
void Layout_SetPartOffsetNamed(void *, const char *, Pos2 *);
void Layout_Update(void *);
void MenuIndicator_Update(void *);
void PopupDialog_Update(void *);
int Equip_ListOwned(EquipEntry *, int, int);
int Layout_FindPart(void *, const char *);
void Layout_GetPartPos(void *, int, Pos2 *);
Color Layout_GetPartColorNamed(void *, const char *);
int Equip_GetSlot0(void);
int Equip_GetSlot1(void);
void ScrollBar_SetPos(void *, Pos2 *);
void EquipMenu_Close(void);
}

extern "C" void EquipMenu_Update(S *menu)
{
    EquipMenu_CallState(menu->state, menu);
    Cur *cur = &menu->cur;
    EquipEntry slots[5];
    if (!EquipMenu_IsSecondListSelected(menu)) {
        Pos2 p(0.0f, cur->slot * 23.0f);
        Layout_SetPartOffsetNamed(menu->l50, g_EquipMenuShar32x3210Part, &p);
        Layout_SetPartOffsetNamed(menu->l50, g_EquipMenuCsl01Part, &p);
    } else {
        Pos2 p(0.0f, (float)cur->row * 21.0f);
        Layout_SetPartOffsetNamed(menu->l50, g_EquipMenuShar32x3203Part, &p);
        Layout_SetPartOffsetNamed(menu->l50, g_EquipMenuSharCsr00Part, &p);
    }
    Layout_Update(menu->l50);
    MenuIndicator_Update(menu->l880);
    PopupDialog_Update(menu->dialog);
    Equip_ListOwned(slots, 5, cur->scroll);
    {
        Pos2 p(0.0f, 0.0f);
        Layout_GetPartPos(menu->l50, Layout_FindPart(menu->l50, g_EquipMenuEquipIcon01Part), &p);
        menu->surf[5].pos = p;
        menu->surf[7].pos = p;
        Color c = Layout_GetPartColorNamed(menu->l50, g_EquipMenuEquipIcon01Part);
        menu->surf[5].SetAlpha(c);
        menu->surf[7].SetIf(Equip_GetSlot0(), c);
    }
    {
        Pos2 p(0.0f, 0.0f);
        Layout_GetPartPos(menu->l50, Layout_FindPart(menu->l50, g_EquipMenuEquipIcon02Part), &p);
        menu->surf[6].pos = p;
        menu->surf[8].pos = p;
        Color c = Layout_GetPartColorNamed(menu->l50, g_EquipMenuEquipIcon02Part);
        menu->surf[6].SetAlpha(c);
        menu->surf[8].SetIf(Equip_GetSlot1(), c);
    }
    {
        Pos2 p(0.0f, 0.0f);
        Layout_GetPartPos(menu->l50, Layout_FindPart(menu->l50, g_EquipMenuCodeIcon00Part), &p);
        menu->surf[9].pos = p;
        Color c = Layout_GetPartColorNamed(menu->l50, g_EquipMenuCodeIcon00Part);
        menu->surf[9].SetAlpha(c);
        Pos2 q(p.x, p.y + 20.0f);
        menu->surf[10].pos = q;
        Color d = c;
        menu->surf[10].SetAlpha(d);
    }
    {
        Color c = Layout_GetPartColorNamed(menu->l50, g_EquipMenuEqpColonPart);
        menu->surf[23].SetB(c.v);
        menu->surf[24].D5(c.v >> 24);
        Pos2 p(0.0f, 0.0f);
        Layout_GetPartPos(menu->l50, Layout_FindPart(menu->l50, g_EquipMenuEqpColonPart), &p);
        menu->surf[23].pos = p;
        p.y += 23.0f;
        menu->surf[24].pos = p;
    }
    {
        Color c = Layout_GetPartColorNamed(menu->l50, g_EquipMenuSharX00Part);
        int i = 0;
        while (i <= 4) {
            menu->surf[i].SetAlpha(c);
            i++;
        }
    }
    {
        Pos2 p(0.0f, 0.0f);
        Layout_GetPartPos(menu->l50, Layout_FindPart(menu->l50, g_EquipMenuScrollbarPart), &p);
        ScrollBar_SetPos(menu->scrollBar, &p);
    }
    if (menu->finished == 1)
        EquipMenu_Close();
}
