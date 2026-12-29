#include "game/mob_part.h"
#include "game/vec.h"
#include "game/layout.h"
#include "game/vec_copy.h"
#include "game/backlog_funcs.h"
#include "game/layout_funcs.h"
#include "game/layout_mob_funcs.h"
#include "game/osioki_funcs.h"
#include "game/layout_globals.h"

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

struct Slot {
    MobPart part;
    unsigned char used, done;
    char p[0xE];
};

struct Osioki {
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
int printf(const char *, ...);
}

inline void Apply(void *h, Slot *slot, const char *&name)
{
    if (slot->used) {
        MobPart *part = (MobPart *)LayoutMob_GetPartNamed((Mob *)h, name);
        if (part) {
            slot->part.flags &= ~4;
            (*(Key *)&slot->part.x) = (*(Key *)&part->x);
            (*(Key *)&slot->part.y) = (*(Key *)&part->y);
            (*(Key *)&slot->part.z) = (*(Key *)&part->z);
            (*(Vec4 *)&slot->part.mtx[12]) = (*(Vec4 *)&part->mtx[12]);
            LayoutMob_SetPartNamed((Mob *)h, name, (const MobPart *)slot);
        }
    }
}

void Osioki_Update(Osioki *osioki)
{
    if (!Backlog_IsOpen())
        Osioki_CallState(osioki->seq, osioki);
    Layout_Update((Layout *)osioki->l230);
    Layout_Update((Layout *)osioki->l1D0);
    Layout_Update((Layout *)osioki->l170);
    Layout_Update((Layout *)osioki->lB0);
    Layout_Update((Layout *)osioki->l110);
    Layout_Update((Layout *)osioki->l50);
    Layout_Update((Layout *)osioki->l290);
    if (osioki->hpAnim == 0) {
        void *h = Layout_GetMob((Layout *)osioki->l290);
        if (h) {
            MobPart *part = (MobPart *)LayoutMob_GetPartNamed((Mob *)h, s_os_hp_00);
            if (part) {
                int n = 0;
                unsigned int i = 0;
                while (n < osioki->damage) {
                    if (!osioki->slot[i].done) {
                        if (!osioki->slot[i].used)
                            printf(s_index_d, i);
                        osioki->slot[i].part = *part;
                        osioki->slot[i].used = 1;
                        n++;
                    }
                    i++;
                    if (i >= 3)
                        break;
                }
            }
        }
        if (Layout_IsMotionStop((Layout *)osioki->l290)) {
            osioki->hpAnim = -1;
            for (unsigned int i = 0; i < 3; i++) {
                if (osioki->slot[i].used)
                    osioki->slot[i].done = 1;
            }
        }
    }
    void *h = Layout_GetMob((Layout *)osioki->l290);
    if (h) {
        Apply(h, &osioki->slot[0], g_OsiokiOsHp01Part);
        Apply(h, &osioki->slot[1], g_OsiokiOsHp02Part);
        Apply(h, &osioki->slot[2], g_OsiokiOsHp03Part);
    }
    Msg cur(osioki->msg);
    if (osioki->mode == 4 || osioki->mode == 5 || osioki->mode == 6 || osioki->mode == 7 || osioki->mode == 8 ||
        osioki->mode == 13 || osioki->mode == 14) {
        Layout *layout = (Layout *)osioki->lB0;
        Pos2W p(0.0f, 0.0f);
        Layout_GetPartPos(layout, Layout_FindPart(layout, s_cursor00), (Vec2 *)&p);
        p.y += cur.a * 21.0f;
        Pos2W d(0.0f, cur.a * 21.0f);
        Layout_SetPartOffsetNamed(layout, s_answer, (const Vec2 *)&d);
        p.x -= g_ScreenCenter.x;
        p.y -= g_ScreenCenter.y;
        osioki->offset = p;
    }
}
