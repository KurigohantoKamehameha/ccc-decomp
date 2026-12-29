#include "game/field_scene.h"
#include "game/vec.h"
#include "game/backlog.h"
#include "game/backlog_buffer.h"
#include "game/text_buf_funcs.h"
#include "game/field_funcs.h"
#include "game/effect_system_funcs.h"
#include "game/sound_funcs.h"
#include "game/text_funcs.h"
#include "game/backlog_funcs.h"
#include "game/sound_globals.h"
#include "game/save.h"
extern "C" {
struct Res {
    char pad00[0x780];
    unsigned int part4Flags;
    char pad784[0x1DC];
    unsigned int part5Flags;
};

struct Lay {
    char pad00[0x88];
    Res *res;
};

struct Lo {
    unsigned int f00;
    Lay *lay;
};

void ScrollBar_Setup(void *, float, float, float, unsigned int, unsigned int);
void ScrollBar_SetPriority(void *, int);
void ScrollBar_SetPos(void *, Vec4 *);
void ScrollBar_ToEnd(void *);
}

static inline void PlaySe(int id, bool ch)
{
    Sound_PlaySeIndex((Sound *)g_Sound, id, ch, 0, 0x7F, 0x40);
}

void Backlog_Open(Backlog *backlog)
{
    if (!((BacklogBuffer *)backlog->log))
        return;
    int n = ((BacklogBuffer *)backlog->log)->count;
    switch (backlog->state) {
    case 1:
        if (n - 1 <= 0)
            return;
        break;
    case 2:
        if (n - 2 <= 0)
            return;
        break;
    default:
        if (!n)
            return;
        break;
    }
    Field_SetFlag(FIELD_BACKLOG_OPEN);
    (*(int *)&g_GameState) = 1;
    EffectSystem_SetPaused(1);
    backlog->step = 10;
    backlog->scrollMax = 0.0f;
    BacklogBuffer *log = ((BacklogBuffer *)backlog->log);
    const char **lines = log->lines;
    int idx, cnt;
    switch (backlog->state) {
    case 1: {
        int v = log->count;
        idx = log->head - 2;
        cnt = v - 1;
        break;
    }
    case 2:
        idx = log->head - 3;
        cnt = log->count - 2;
        break;
    default:
        cnt = log->count;
        idx = log->head - 1;
        break;
    }
    for (int i = 0; i < cnt; i++, idx--) {
        const char **p = &lines[idx & (((BacklogBuffer *)backlog->log)->capacity - 1)];
        if (*p) {
            int lc = 0;
            int len;
            len = Text_Parse(*p, -1, -1, -1, -1, 0, &lc, 0, 0, &len, 10);
            Text_Expand(*p, TextBuf_Reserve(len + 1), len + 1);
            backlog->scrollMax += lc;
        } else {
            backlog->scrollMax += 1.0f;
        }
    }
    float u = 0.0f, h, z;
    float t = backlog->scrollMax;
    if (t <= 9.0f) {
        z = 0.0f;
        u = z + 1.0f;
        backlog->scrollMax = z;
        h = t;
        h *= 24.0f;
    } else {
        z = t - 9.0f;
        u = z + 1.0f;
        backlog->scrollMax = z;
        h = 9.0f;
        h *= 24.0f;
    }
    Vec4 p;
    p.x = 468.0f;
    p.y = 28.0f;
    ScrollBar_Setup(backlog->bar, 216.0f, t * 24.0f, u, 0xFF7BA100, 0xFF2C3312);
    Vec4 *pp = &p;
    ScrollBar_SetPriority(backlog->bar, 0xD);
    ScrollBar_SetPos(backlog->bar, pp);
    ScrollBar_ToEnd(backlog->bar);
    backlog->scrollMax *= 24.0f;
    backlog->scroll = h;
    backlog->lineHeight = 16.0f;
    backlog->scrollOffset = 0.0f;
    if (backlog->scrollMax <= 9.0f) {
        ((Lo *)backlog->mob)->lay->res->part4Flags |= 4;
    } else {
        ((Lo *)backlog->mob)->lay->res->part4Flags &= ~4;
    }
    ((Lo *)backlog->mob)->lay->res->part5Flags |= 4;
    PlaySe(0, false);
}
