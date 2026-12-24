#include "game/screen_state.h"
#include "game/layout.h"
#include "game/save.h"
#include "game/vec_copy.h"
#include "game/my_room_funcs.h"
#include "game/tex_bank_funcs.h"
#include "game/menu_indicator_funcs.h"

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

struct MyRoomView {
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
extern const char D_089BD0B0[1], D_089BD0DC[1];
extern const ScreenStateFunc D_089BCD98;
extern const ScreenStateFunc MyRoom_UpdateSelect_method;
extern const ScreenStateFunc MyRoom_StartOpen_method;
extern const char *D_08A29618;
void Layout_SetPartNamed(void *, const char *, int);
void Layout_ShowPartNamed(void *, const char *, unsigned char);
void Layout_GetPartPos(void *, int, Pos2W *);
LayoutColor Layout_GetPartColorNamed(void *, const char *);
void Layout_SetPartColor(void *, int, int);
void Layout_NegatePriorities(void *);
void Layout_Draw(void *);
void Layout_RestorePriorities(void *);
}

static inline void SetColor(Ind *d, LayoutColor c)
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

extern "C" int Layout_FindPart(Layout *layout, const char *name);

void MyRoom_Draw(MyRoomView *o)
{
    Off off = o->off;
    const char *name = o->name;
    if (!MyRoom_IsState((ScreenState *)name, D_089BCD98) &&
        !MyRoom_IsState((ScreenState *)name, MyRoom_UpdateSelect_method) &&
        !MyRoom_IsState((ScreenState *)name, MyRoom_StartOpen_method))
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
    Layout_GetPartPos(o->layout, Layout_FindPart((Layout *)o->layout, D_089BD0DC), &pos);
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
    LayoutColor color = Layout_GetPartColorNamed(o->layout, D_089BD0DC);
    SetColor(&o->ind, color);
    switch (o->mode) {
    case 0:
        MyRoom_DrawPage0((MyRoom *)o);
        break;
    case 2:
        MyRoom_DrawPage2((MyRoom *)o);
        break;
    case 3:
        MyRoom_DrawPage3((MyRoom *)o);
        break;
    case 1:
        MyRoom_DrawPage1((MyRoom *)o);
        break;
    case 4:
        MyRoom_DrawPage4((MyRoom *)o);
        break;
    case 5:
        MyRoom_DrawPage5((MyRoom *)o);
        break;
    case 7:
        MyRoom_DrawPage7((MyRoom *)o);
        break;
    case 9:
        MyRoom_DrawPage9((MyRoom *)o);
        break;
    case 6:
    case 8:
    case 10:
        MyRoom_DrawPage10((MyRoom *)o);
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
    MenuIndicator_Draw((Layout *)&o->ind);
}
