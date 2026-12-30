#include "game/osioki.h"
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
struct Key {
    float a, b, c, d, e;
    int f, g, h;
};

extern const char s_os_hp_00[1], s_index_d[1], s_cursor00[1], s_answer[1];
extern const char *g_OsiokiOsHp01Part, *g_OsiokiOsHp02Part, *g_OsiokiOsHp03Part;
int printf(const char *, ...);
}

inline void Apply(void *h, OsiokiHeart *slot, const char *&name)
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
        Osioki_CallState(&osioki->state, osioki);
    Layout_Update((Layout *)&osioki->sgLayout);
    Layout_Update((Layout *)&osioki->charaLayout);
    Layout_Update((Layout *)&osioki->filterLayout);
    Layout_Update((Layout *)&osioki->selectLayout);
    Layout_Update((Layout *)&osioki->cursorLayout);
    Layout_Update((Layout *)&osioki->startLayout);
    Layout_Update((Layout *)&osioki->hpLayout);
    if (osioki->hpAnim == 0) {
        void *h = Layout_GetMob((Layout *)&osioki->hpLayout);
        if (h) {
            MobPart *part = (MobPart *)LayoutMob_GetPartNamed((Mob *)h, s_os_hp_00);
            if (part) {
                int n = 0;
                unsigned int i = 0;
                while (n < osioki->damage) {
                    if (!osioki->hearts[i].done) {
                        if (!osioki->hearts[i].used)
                            printf(s_index_d, i);
                        osioki->hearts[i].part = *part;
                        osioki->hearts[i].used = 1;
                        n++;
                    }
                    i++;
                    if (i >= 3)
                        break;
                }
            }
        }
        if (Layout_IsMotionStop((Layout *)&osioki->hpLayout)) {
            osioki->hpAnim = -1;
            for (unsigned int i = 0; i < 3; i++) {
                if (osioki->hearts[i].used)
                    osioki->hearts[i].done = 1;
            }
        }
    }
    void *h = Layout_GetMob((Layout *)&osioki->hpLayout);
    if (h) {
        Apply(h, &osioki->hearts[0], g_OsiokiOsHp01Part);
        Apply(h, &osioki->hearts[1], g_OsiokiOsHp02Part);
        Apply(h, &osioki->hearts[2], g_OsiokiOsHp03Part);
    }
    OsiokiParams cur(osioki->params);
    if (osioki->mode == 4 || osioki->mode == 5 || osioki->mode == 6 || osioki->mode == 7 || osioki->mode == 8 ||
        osioki->mode == 13 || osioki->mode == 14) {
        Layout *layout = (Layout *)&osioki->selectLayout;
        Pos2W p(0.0f, 0.0f);
        Layout_GetPartPos(layout, Layout_FindPart(layout, s_cursor00), (Vec2 *)&p);
        p.y += cur.cursor * 21.0f;
        Pos2W d(0.0f, cur.cursor * 21.0f);
        Layout_SetPartOffsetNamed(layout, s_answer, (const Vec2 *)&d);
        p.x -= g_ScreenCenter.x;
        p.y -= g_ScreenCenter.y;
        *(Pos2W *)&osioki->offset = p;
    }
}
