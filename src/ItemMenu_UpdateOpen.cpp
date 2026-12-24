#include "game/layout.h"
#include "game/part_id.h"
#include "game/state_prop.h"

struct Surface {
    char p[0x20];
    int color;
    int layer, priority, image, f30, flags, enabled;
    char q[0x14];

    void Dark()
    {
        int c = color;
        color = (((c >> 16) & 0xFF) << 16) | (((c >> 8) & 0xFF) << 8) | (c & 0xFF);
    }
};

struct Row {
    Surface a, b, c, d;
};

struct Pair {
    Surface a, b;
};

struct Data {
    int a, b, c, d, e, f;
    unsigned char g;
};

struct S {
    char p[0x50];
    char l50[0x60];
    Row row[6];
    Pair pair[2];
    char indicator[0x80];
    char scrollBar[0x9C];
    char state[0x10];
    int phase;
    Data d;
    int tab;
};

extern "C" {
void ItemMenu_SetPhase(void *, int);
void Layout_Setup(void *, int, int, int, bool, bool);
extern const PartId D_089B757C[7];
extern const char *g_ItemMenuOpenParts[4];
void Layout_SetPartNamed(void *, const char *, int);
void Layout_ShowPartNamed(void *, const char *, bool);
void Layout_PlayMotion(void *, int, int, int);
void Surface_SetResource(void *, int);
extern int D_089BB8A8;
void MenuIndicator_Init(void *);
void Layout_SetPriority(void *, int);
int ItemMenu_CountItems(S *);
int ItemMenu_CountEquips(S *);
void ScrollBar_SetupEx(void *, float, float, int, int, float, int, int);
void ScrollBar_SetAdditive(void *);
int Layout_IsMotionStop(void *);
extern const MethodValue ItemMenu_UpdateMain_method;
void ItemMenu_SetState(void *, const MethodValue &, bool);
}

inline void I13(Surface *f, int id)
{
    Surface_SetResource(f, id);
    f->enabled = 1;
    f->priority = 13;
    f->Dark();
}

inline void I14(Surface *f, int id)
{
    Surface_SetResource(f, id);
    f->enabled = 1;
    f->priority = 14;
    f->Dark();
}

inline void Kd(Surface *f, int k)
{
    f->priority = k;
}

inline void Rs(Surface *f, int id)
{
    Surface_SetResource(f, id);
    f->enabled = 1;
}

inline void K2(Surface *f, int id, int k)
{
    Rs(f, id);
    Kd(f, k);
    f->Dark();
}

inline void Kl(Surface *f, int id)
{
    int k = 13;
    Surface_SetResource(f, id);
    f->enabled = 1;
    f->priority = k;
    f->Dark();
}

inline void Fl(Surface *f, int k)
{
    f->flags |= k;
}

inline int Count(S *s)
{
    return s->tab == 0 ? ItemMenu_CountItems(s) : ItemMenu_CountEquips(s);
}

extern "C" void ItemMenu_UpdateOpen(void *sArg)
{
    S *s = (S *)sArg;
    switch (s->phase) {
    case 0: {
        Data *d = &s->d;
        if (d->g == 1)
            ItemMenu_SetPhase(s->state, 1);
        break;
    }
    case 1: {
        Layout_Setup(s->l50, 0x406, 0x406, 0x135, true, true);
        for (unsigned int i = 0; i < 7; i++)
            Layout_SetPartNamed(s->l50, D_089B757C[i].name, D_089B757C[i].id);
        for (unsigned int i = 0; i < 4; i++)
            Layout_ShowPartNamed(s->l50, g_ItemMenuOpenParts[i], false);
        Layout_PlayMotion(s->l50, 0, 0, 0);
        for (int i = 0; i < 6; i++) {
            K2(&s->row[i].a, 0x1350015, 13);
            Fl(&s->row[i].a, D_089BB8A8);
            I13(&s->row[i].b, 0x1340005);
            I13(&s->row[i].c, 0x1340004);
            Kl(&s->row[i].d, 0x1340044);
        }
        for (int i = 0; i < 2; i++) {
            I14(&s->pair[i].a, 0x1340000);
            I14(&s->pair[i].b, 0x134000E);
        }
        MenuIndicator_Init(s->indicator);
        Layout_SetPriority(s->indicator, 14);
        int n = Count(s);
        float h = (float)n;
        ScrollBar_SetupEx(s->scrollBar, 126.0f, h * 21.0f, 0xFFBA8914, 0xFF293E00, h, 1, 14);
        ScrollBar_SetAdditive(s->scrollBar);
        ItemMenu_SetPhase(s->state, 2);
        break;
    }
    case 2:
        if (Layout_IsMotionStop(s->l50) == 1)
            ItemMenu_SetState(s->state, ItemMenu_UpdateMain_method, false);
        break;
    }
}
