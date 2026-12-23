#include "game/vec.h"

extern "C" {

struct Log {
    int total, cap, count;
    int f0C, f10;
    const char *lines[1];
};

struct Res {
    char pad00[0x780];
    unsigned int f780;
    char pad784[0x1DC];
    unsigned int f960;
};

struct Lay {
    char pad00[0x88];
    Res *res;
};

struct Lo {
    unsigned int f00;
    Lay *lay;
};

struct Obj {
    char pad00[0x48];
    Lo *lo;
    int f4C;
    char bar[0x90];
    Log *log;
    int fE4;
    int mode;
    int fEC;
    float f0, f4, f8, fC;
};

extern int g_GameState;
extern void *g_Sound;

void Field_SetFlag(int);
void EffectSystem_SetPaused(int);
int Text_Parse(const char *, int, int, int, int, int, int *, int, int, int *, int);
char *TextBuf_Reserve(int);
void Text_Expand(const char *, char *, int);
void func_0889CA0C(void *, float, float, float, unsigned int, unsigned int);
void func_0889CDDC(void *, int);
void func_0889CD2C(void *, Vec4 *);
void func_0889CCB0(void *);
void Sound_PlaySeIndex(void *, int, bool, int, int, int);
}

static inline void PlaySe(int id, bool ch) {
    Sound_PlaySeIndex(g_Sound, id, ch, 0, 0x7F, 0x40);
}

extern "C" void Backlog_Open(Obj *s) {
    if (!s->log) return;
    int n = s->log->count;
    switch (s->mode) {
    case 1:
        if (n - 1 <= 0) return;
        break;
    case 2:
        if (n - 2 <= 0) return;
        break;
    default:
        if (!n) return;
        break;
    }
    Field_SetFlag(0x80);
    g_GameState = 1;
    EffectSystem_SetPaused(1);
    s->fE4 = 10;
    s->fC = 0.0f;
    Log *log = s->log;
    const char **lines = log->lines;
    int idx, cnt;
    switch (s->mode) {
    case 1: {
        int v = log->count;
        idx = log->total - 2;
        cnt = v - 1;
        break;
    }
    case 2:
        idx = log->total - 3;
        cnt = log->count - 2;
        break;
    default:
        cnt = log->count;
        idx = log->total - 1;
        break;
    }
    for (int i = 0; i < cnt; i++, idx--) {
        const char **p = &lines[idx & (s->log->cap - 1)];
        if (*p) {
            int lc = 0;
            int len;
            len = Text_Parse(*p, -1, -1, -1, -1, 0, &lc, 0, 0, &len, 10);
            Text_Expand(*p, TextBuf_Reserve(len + 1), len + 1);
            s->fC += lc;
        } else {
            s->fC += 1.0f;
        }
    }
    float u = 0.0f, h, z;
    float t = s->fC;
    if (t <= 9.0f) {
        z = 0.0f;
        u = z + 1.0f;
        s->fC = z;
        h = t;
        h *= 24.0f;
    } else {
        z = t - 9.0f;
        u = z + 1.0f;
        s->fC = z;
        h = 9.0f;
        h *= 24.0f;
    }
    Vec4 p;
    p.x = 468.0f;
    p.y = 28.0f;
    func_0889CA0C(s->bar, 216.0f, t * 24.0f, u, 0xFF7BA100, 0xFF2C3312);
    Vec4 *pp = &p;
    func_0889CDDC(s->bar, 0xD);
    func_0889CD2C(s->bar, pp);
    func_0889CCB0(s->bar);
    s->fC *= 24.0f;
    s->f4 = h;
    s->f0 = 16.0f;
    s->f8 = 0.0f;
    if (s->fC <= 9.0f) {
        s->lo->lay->res->f780 |= 4;
    } else {
        s->lo->lay->res->f780 &= ~4;
    }
    s->lo->lay->res->f960 |= 4;
    PlaySe(0, false);
}
