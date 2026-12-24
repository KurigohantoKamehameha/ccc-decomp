#include "game/vec.h"
#include "game/layout.h"
#include "game/vec_copy.h"

extern "C" {
struct Msg {
    int a, b;
    unsigned char c, d;

    Msg() {}

    Msg(const Msg &o)
    {
        a = o.a;
        b = o.b;
        c = o.c;
        d = o.d;
    }
};

struct Key {
    float a, b, c, d, e;
    int f, g, h;
};

struct Part {
    int flags;
    char p[0x30];
    Key k[3];
    char q[0x13C];
    Vec4 v;
};

struct Slot {
    Part part;
    unsigned char used, done;
    char p[0xE];
};

struct S {
    char p[0x50];
    char l50[0x60], lB0[0x60], l110[0x60], l170[0x60], l1D0[0x60], l230[0x60], l290[0x60];
    char f2F0[0xC];
    char seq[0x14];
    Msg msg;
    int mode, modeStep, charaId, f328, f32C;
    Pos2W offset;
    char f340[4];
    int hpAnim, hp, damage;
    Slot slot[3];
};

extern const char s_os_hp_00[1], s_index_d[1], s_cursor00[1], s_answer[1];
extern const char *g_OsiokiOsHp01Part, *g_OsiokiOsHp02Part, *g_OsiokiOsHp03Part;
extern Pos2W g_ScreenCenter;
int Backlog_IsOpen(void);
void Osioki_CallState(void *, S *);
void Layout_Update(void *);
void *Layout_GetMob(void *);
Part *LayoutMob_GetPartNamed(void *, const char *);
int printf(const char *, ...);
int Layout_IsMotionStop(void *);
void LayoutMob_SetPartNamed(void *, const char *, Slot *);
int Layout_FindPart(void *, const char *);
void Layout_GetPartPos(void *, int, Pos2W *);
void Layout_SetPartOffsetNamed(void *, const char *, Pos2W *);
}

inline void Apply(void *h, Slot *t, const char *&name)
{
    if (t->used) {
        Part *q = LayoutMob_GetPartNamed(h, name);
        if (q) {
            t->part.flags &= ~4;
            t->part.k[0] = q->k[0];
            t->part.k[1] = q->k[1];
            t->part.k[2] = q->k[2];
            t->part.v = q->v;
            LayoutMob_SetPartNamed(h, name, t);
        }
    }
}

extern "C" void Osioki_Update(S *s)
{
    if (!Backlog_IsOpen())
        Osioki_CallState(s->seq, s);
    Layout_Update(s->l230);
    Layout_Update(s->l1D0);
    Layout_Update(s->l170);
    Layout_Update(s->lB0);
    Layout_Update(s->l110);
    Layout_Update(s->l50);
    Layout_Update(s->l290);
    if (s->hpAnim == 0) {
        void *h = Layout_GetMob(s->l290);
        if (h) {
            Part *q = LayoutMob_GetPartNamed(h, s_os_hp_00);
            if (q) {
                int n = 0;
                unsigned int i = 0;
                while (n < s->damage) {
                    if (!s->slot[i].done) {
                        if (!s->slot[i].used)
                            printf(s_index_d, i);
                        s->slot[i].part = *q;
                        s->slot[i].used = 1;
                        n++;
                    }
                    i++;
                    if (i >= 3)
                        break;
                }
            }
        }
        if (Layout_IsMotionStop(s->l290)) {
            s->hpAnim = -1;
            for (unsigned int i = 0; i < 3; i++) {
                if (s->slot[i].used)
                    s->slot[i].done = 1;
            }
        }
    }
    void *h = Layout_GetMob(s->l290);
    if (h) {
        Apply(h, &s->slot[0], g_OsiokiOsHp01Part);
        Apply(h, &s->slot[1], g_OsiokiOsHp02Part);
        Apply(h, &s->slot[2], g_OsiokiOsHp03Part);
    }
    Msg cur(s->msg);
    if (s->mode == 4 || s->mode == 5 || s->mode == 6 || s->mode == 7 || s->mode == 8 || s->mode == 13 ||
        s->mode == 14) {
        Layout *l = (Layout *)s->lB0;
        Pos2W p(0.0f, 0.0f);
        Layout_GetPartPos(l, Layout_FindPart(l, s_cursor00), &p);
        p.y += cur.a * 21.0f;
        Pos2W d(0.0f, cur.a * 21.0f);
        Layout_SetPartOffsetNamed(l, s_answer, &d);
        p.x -= g_ScreenCenter.x;
        p.y -= g_ScreenCenter.y;
        s->offset = p;
    }
}
