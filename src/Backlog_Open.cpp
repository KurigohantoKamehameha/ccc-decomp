#include "game/vec.h"
#include "game/backlog.h"
#include "game/backlog_buffer.h"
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

extern int g_GameState;
extern void *g_Sound;

void Field_SetFlag(int);
void EffectSystem_SetPaused(int);
int Text_Parse(const char *, int, int, int, int, int, int *, int, int, int *, int);
char *TextBuf_Reserve(int);
void Text_Expand(const char *, char *, int);
void ScrollBar_Setup(void *, float, float, float, unsigned int, unsigned int);
void ScrollBar_SetPriority(void *, int);
void ScrollBar_SetPos(void *, Vec4 *);
void ScrollBar_ToEnd(void *);
void Sound_PlaySeIndex(void *, int, bool, int, int, int);
}

static inline void PlaySe(int id, bool ch)
{
    Sound_PlaySeIndex(g_Sound, id, ch, 0, 0x7F, 0x40);
}

extern "C" void Backlog_Open(Backlog *s)
{
    if (!((BacklogBuffer *)s->log))
        return;
    int n = ((BacklogBuffer *)s->log)->count;
    switch (s->state) {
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
    Field_SetFlag(0x80);
    g_GameState = 1;
    EffectSystem_SetPaused(1);
    s->step = 10;
    s->scrollMax = 0.0f;
    BacklogBuffer *log = ((BacklogBuffer *)s->log);
    const char **lines = log->lines;
    int idx, cnt;
    switch (s->state) {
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
        const char **p = &lines[idx & (((BacklogBuffer *)s->log)->capacity - 1)];
        if (*p) {
            int lc = 0;
            int len;
            len = Text_Parse(*p, -1, -1, -1, -1, 0, &lc, 0, 0, &len, 10);
            Text_Expand(*p, TextBuf_Reserve(len + 1), len + 1);
            s->scrollMax += lc;
        } else {
            s->scrollMax += 1.0f;
        }
    }
    float u = 0.0f, h, z;
    float t = s->scrollMax;
    if (t <= 9.0f) {
        z = 0.0f;
        u = z + 1.0f;
        s->scrollMax = z;
        h = t;
        h *= 24.0f;
    } else {
        z = t - 9.0f;
        u = z + 1.0f;
        s->scrollMax = z;
        h = 9.0f;
        h *= 24.0f;
    }
    Vec4 p;
    p.x = 468.0f;
    p.y = 28.0f;
    ScrollBar_Setup(s->bar, 216.0f, t * 24.0f, u, 0xFF7BA100, 0xFF2C3312);
    Vec4 *pp = &p;
    ScrollBar_SetPriority(s->bar, 0xD);
    ScrollBar_SetPos(s->bar, pp);
    ScrollBar_ToEnd(s->bar);
    s->scrollMax *= 24.0f;
    s->scroll = h;
    s->lineHeight = 16.0f;
    s->scrollOffset = 0.0f;
    if (s->scrollMax <= 9.0f) {
        ((Lo *)s->mob)->lay->res->part4Flags |= 4;
    } else {
        ((Lo *)s->mob)->lay->res->part4Flags &= ~4;
    }
    ((Lo *)s->mob)->lay->res->part5Flags |= 4;
    PlaySe(0, false);
}
