#include "game/layout.h"
#include "game/vec.h"

struct Vec2WAView : Vec2WA {
    Vec2WAView() {}

    Vec2WAView(float a, float b)
    {
        x = a;
        y = b;
    }
};

struct Off {
    int a, b, c, d, e, f;
    unsigned char g;

    Off(const Off &o) : a(o.a), b(o.b), c(o.c), d(o.d), e(o.e), f(o.f), g(o.g) {}
};

struct Item {
    int f0;
    const char *name[3];
    int f10, f14;
    float offsetY;
    int f1C;
};

template <int N> struct List {
    Item items[N];
    int count;

    Item *Get(int i) { return &items[i]; }
};

struct Obj {
    char p0[0x50];
    char layout[0x60];
    char layout2[0x60];
    char seq[0x14];
    Off off;
    char ind[0x70];
    int mode;
    char p1B4[0xC];
    List<5> l0;
    List<6> l1;
    List<6> l2;
    List<2> l3;
    List<6> l4;
    List<6> l5;
    char p5B8[0x2D];
    unsigned char glassPickerActive, legPickerActive, viewerActive, ready, iconVisible;
};

struct Names {
    const char *n[3];
};

extern "C" {
extern const char D_089BCD98[1], MyRoom_UpdateSelect_method[1], MyRoom_StartOpen_method[1], D_089BD0C8[1];
extern Names D_089BCF78[6];
int Backlog_IsOpen(void);
void MyRoom_CallState(void *, Obj *);
int MyRoom_IsState(void *, const char *);
void Layout_SetPartOffsetNamed(void *, const char *, const Vec2WAView *);
void Layout_ShowPartNamed(void *, const char *, int);
void Layout_ResetPartOffsetNamed(void *, const char *);
void Layout_Update(void *);
void MenuIndicator_Update(void *);
void MyRoom_Detach(void);
void MyRoom_Update(Obj *o);
}

inline void HideAll(Obj *o)
{
    for (unsigned int i = 0; i < 6; i++) {
        Layout_ShowPartNamed(o->layout, D_089BCF78[i].n[0], 0);
        Layout_ShowPartNamed(o->layout, D_089BCF78[i].n[1], 0);
        Layout_ShowPartNamed(o->layout, D_089BCF78[i].n[2], 0);
    }
}

inline void Show(Obj *o, const char *n, const Vec2WAView &p)
{
    Layout_ShowPartNamed(o->layout, n, 1);
    Layout_SetPartOffsetNamed(o->layout, n, &p);
}

template <int N> inline void ShowList(Obj *o, List<N> &l)
{
    Item *b = l.items;
    for (int i = 0; i < l.count; i++) {
        Item *it = &b[i];
        Vec2WAView p(0.0f, it->offsetY);
        Layout_ShowPartNamed(o->layout, it->name[0], 1);
        Layout_SetPartOffsetNamed(o->layout, it->name[0], &p);
        Layout_ShowPartNamed(o->layout, it->name[1], 1);
        Layout_SetPartOffsetNamed(o->layout, it->name[1], &p);
        Layout_ShowPartNamed(o->layout, it->name[2], 1);
        Layout_SetPartOffsetNamed(o->layout, it->name[2], &p);
    }
}

void MyRoom_Update(Obj *o)
{
    if (!Backlog_IsOpen())
        MyRoom_CallState(o->seq, o);
    Off off = o->off;
    if (MyRoom_IsState(o->seq, D_089BCD98) || MyRoom_IsState(o->seq, MyRoom_UpdateSelect_method) ||
        MyRoom_IsState(o->seq, MyRoom_StartOpen_method)) {
        if (o->glassPickerActive == 1) {
            Vec2WAView p(off.c * 145.0f, off.d * 21.0f);
            Layout_SetPartOffsetNamed(o->layout, D_089BD0C8, &p);
        } else if (o->legPickerActive == 1) {
            Vec2WAView p(off.e * 145.0f, off.f * 21.0f);
            Layout_SetPartOffsetNamed(o->layout, D_089BD0C8, &p);
        } else {
            Vec2WAView p(0.0f, off.a * 21.0f);
            Layout_SetPartOffsetNamed(o->layout, D_089BD0C8, &p);
        }
        for (unsigned int i = 0; i < 6; i++) {
            Layout_ShowPartNamed(o->layout, D_089BCF78[i].n[0], 1);
            Layout_ResetPartOffsetNamed(o->layout, D_089BCF78[i].n[0]);
            Layout_ShowPartNamed(o->layout, D_089BCF78[i].n[1], 1);
            Layout_ResetPartOffsetNamed(o->layout, D_089BCF78[i].n[1]);
            Layout_ShowPartNamed(o->layout, D_089BCF78[i].n[2], 1);
            Layout_ResetPartOffsetNamed(o->layout, D_089BCF78[i].n[2]);
        }
        switch (o->mode) {
        case 0:
            HideAll(o);
            ShowList(o, o->l0);
            break;
        case 2:
            HideAll(o);
            ShowList(o, o->l1);
            break;
        case 3:
            HideAll(o);
            ShowList(o, o->l2);
            break;
        case 4:
            HideAll(o);
            ShowList(o, o->l3);
            break;
        case 7:
            HideAll(o);
            ShowList(o, o->l4);
            break;
        case 9:
            HideAll(o);
            ShowList(o, o->l5);
            break;
        }
    }
    Layout_Update(o->layout);
    Layout_Update(o->layout2);
    MenuIndicator_Update(o->ind);
    if (off.g == 1)
        MyRoom_Detach();
}
