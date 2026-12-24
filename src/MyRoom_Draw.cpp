#include "game/layout.h"
#include "game/save.h"
#include "game/vec_copy.h"

union Color {
    int word;
    unsigned char rgba[4];
};

struct Item {
    int kind;
    int f[7];
};

struct Off {
    int row, count, x5, y5, x6, y6;
    bool g;

    Off(const Off &o) : row(o.row), count(o.count), x5(o.x5), y5(o.y5), x6(o.x6), y6(o.y6), g(o.g) {}
};

struct Ind {
    char p[0x24];
    int count;
    char p28[0x18];
    Pos2W pos;
};

struct Obj {
    char p0[0x50];
    char layout[0x60];
    char layout2[0x60];
    char name[0x14];
    Off off;
    Ind ind;
    char p190[0x20];
    int mode;
    char p1B4[0x174];
    char items0[0x1C];
    Item items[5];
    int f3E4;
    int count;
    char p3EC[0x5E5 - 0x3EC];
    unsigned char glassPickerActive, legPickerActive, viewerActive, ready, iconVisible;
};

extern "C" {
extern const char D_089BCD98[1], MyRoom_UpdateSelect_method[1], MyRoom_StartOpen_method[1], D_089BD0B0[1],
    D_089BD0DC[1];
extern const char *D_08A29618;
int MyRoom_IsState(const char *, const char *);
int TexBank_Get(int);
void Layout_SetPartNamed(void *, const char *, int);
void Layout_ShowPartNamed(void *, const char *, unsigned char);
int Layout_FindPart(void *, const char *);
void Layout_GetPartPos(void *, int, Pos2W *);
Color Layout_GetPartColorNamed(void *, const char *);
void Layout_SetPartColor(void *, int, int);
void MyRoom_DrawPage0(Obj *);
void MyRoom_DrawPage2(Obj *);
void MyRoom_DrawPage3(Obj *);
void MyRoom_DrawPage1(Obj *);
void MyRoom_DrawPage4(Obj *);
void MyRoom_DrawPage5(Obj *);
void MyRoom_DrawPage7(Obj *);
void MyRoom_DrawPage9(Obj *);
void MyRoom_DrawPage10(Obj *);
void Layout_NegatePriorities(void *);
void Layout_Draw(void *);
void Layout_RestorePriorities(void *);
void MenuIndicator_Draw(void *);
}

static inline void SetColor(Ind *d, Color c)
{
    for (int i = 0; i < d->count; i++)
        Layout_SetPartColor(d, i, c.word);
}

static inline void SetPos(Ind *d, const Pos2W &pos)
{
    d->pos = pos;
}

#define PAGE(N)                                                                                                        \
    if (cur > o->count - 2) {                                                                                          \
        part = -1;                                                                                                     \
    } else {                                                                                                           \
        switch (o->items[cur].kind) {                                                                                  \
        case 14:                                                                                                       \
            bank = N;                                                                                                  \
            part = N << 16;                                                                                            \
            break;                                                                                                     \
        case 15:                                                                                                       \
            bank = N;                                                                                                  \
            part = (N << 16) + 1;                                                                                      \
            break;                                                                                                     \
        case 16:                                                                                                       \
            bank = N;                                                                                                  \
            part = (N << 16) + 2;                                                                                      \
            break;                                                                                                     \
        case 17:                                                                                                       \
            bank = N;                                                                                                  \
            part = (N << 16) + 3;                                                                                      \
            break;                                                                                                     \
        case 18:                                                                                                       \
            bank = N;                                                                                                  \
            part = (N << 16) + 4;                                                                                      \
            break;                                                                                                     \
        }                                                                                                              \
    }

extern "C" void MyRoom_Draw(Obj *o)
{
    Off off = o->off;
    const char *name = o->name;
    if (!MyRoom_IsState(name, D_089BCD98) && !MyRoom_IsState(name, MyRoom_UpdateSelect_method) &&
        !MyRoom_IsState(name, MyRoom_StartOpen_method))
        return;
    int part = -1;
    int cur = off.row;
    int page = g_Save.servantId;
    int bank = -1;
    switch (page) {
    case 17:
        PAGE(666)
        break;
    case 18:
        PAGE(667)
        break;
    case 19:
        PAGE(668)
        break;
    case 20:
        if (cur > o->count - 2) {
            part = -1;
        } else {
            switch (o->items[cur].kind) {
            case 14:
                bank = 669;
                part = 669 << 16;
                break;
            case 16:
                bank = 669;
                part = (669 << 16) + 1;
                break;
            case 17:
                bank = 669;
                part = (669 << 16) + 2;
                break;
            case 18:
                bank = 669;
                part = (669 << 16) + 3;
                break;
            }
        }
        break;
    }
    if (!TexBank_Get(bank))
        part = -1;
    Layout_SetPartNamed(o->layout, D_08A29618, part);
    if (o->mode == 3)
        Layout_ShowPartNamed(o->layout, D_08A29618, 1);
    else
        Layout_ShowPartNamed(o->layout, D_08A29618, 0);
    Pos2W pos(0.0f, 0.0f);
    Layout_GetPartPos(o->layout, Layout_FindPart(o->layout, D_089BD0DC), &pos);
    if (o->glassPickerActive == 1) {
        pos.x += off.x5 * 145.0f;
        pos.y += off.y5 * 21.0f;
        SetPos(&o->ind, pos);
    } else if (o->legPickerActive == 1) {
        pos.x += off.x6 * 145.0f;
        pos.y += off.y6 * 21.0f;
        SetPos(&o->ind, pos);
    } else {
        pos.y += off.row * 21.0f;
        SetPos(&o->ind, pos);
    }
    Color color = Layout_GetPartColorNamed(o->layout, D_089BD0DC);
    SetColor(&o->ind, color);
    switch (o->mode) {
    case 0:
        MyRoom_DrawPage0(o);
        break;
    case 2:
        MyRoom_DrawPage2(o);
        break;
    case 3:
        MyRoom_DrawPage3(o);
        break;
    case 1:
        MyRoom_DrawPage1(o);
        break;
    case 4:
        MyRoom_DrawPage4(o);
        break;
    case 5:
        MyRoom_DrawPage5(o);
        break;
    case 7:
        MyRoom_DrawPage7(o);
        break;
    case 9:
        MyRoom_DrawPage9(o);
        break;
    case 6:
    case 8:
    case 10:
        MyRoom_DrawPage10(o);
        break;
    }
    Layout_ShowPartNamed(o->layout, D_089BD0B0, o->iconVisible);
    if (o->viewerActive) {
        Layout_NegatePriorities(o->layout);
        Layout_Draw(o->layout);
        Layout_RestorePriorities(o->layout);
    } else {
        Layout_Draw(o->layout);
    }
    Layout_Draw(o->layout2);
    MenuIndicator_Draw(&o->ind);
}
