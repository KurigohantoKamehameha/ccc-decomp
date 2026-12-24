#include "game/vec.h"
#include "game/trail.h"

struct Vtx {
    Vec3 pos;
    float u, v;
    unsigned char a;
};

struct G16 {
    unsigned c;
    Vec3 pos;
};

struct G24 {
    float u, v;
    unsigned c;
    Vec3 pos;
};

extern "C" {
int Trail_CountActive(Trail *);
Vtx *EffectHeap_New(unsigned);
void EffectHeap_Free(void *);
void sceGuDisable(int);
void Vfpu_Mat4Identity(Mat4A *);
void sceGuSetMatrix(int, Mat4A *);
int Trail_BuildVertices(Trail *, Vtx *, unsigned char *, int);
int Trail_BuildTexVertices(Trail *, Vtx *, unsigned char *, int);
void *sceGuGetMemory(int);
void sceGuDrawArray(int, int, int, void *, void *);
}

inline unsigned Col(unsigned char *c)
{
    unsigned r = c[1] << 8 | c[0];
    r |= c[3] << 24;
    r |= c[2] << 16;
    return r;
}

inline unsigned Col2(unsigned char *c)
{
    unsigned r = c[1] << 16 | c[0];
    r |= c[3] << 24;
    r |= c[2] << 16;
    return r;
}

extern "C" void Trail_DrawStrip(Trail *o, unsigned char type, unsigned char n, unsigned char *c)
{
    Mat4A m;
    int i;
    G24 *g;
    if (Trail_CountActive(o) < 2 || n <= 0 || c[3] == 0)
        return;
    Vtx *v = EffectHeap_New(o->count * 48);
    if (v) {
        sceGuDisable(5);
        Vfpu_Mat4Identity(&m);
        sceGuSetMatrix(2, &m);
        switch (type) {
        case 0: {
            int cnt = Trail_BuildVertices(o, v, c, n);
            G16 *g = (G16 *)sceGuGetMemory(cnt * sizeof(G16));
            int last = cnt - 2;
            for (i = 0; i < cnt; i++) {
                g[i].c = Col(c);
                g[i].pos = v[i].pos;
            }
            sceGuDrawArray(4, 0x19C, last, 0, g);
            break;
        }
        case 1: {
            int cnt = Trail_BuildTexVertices(o, v, c, n);
            g = (G24 *)sceGuGetMemory(cnt * sizeof(G24));
            int last = cnt - 2;
            for (i = 0; i < cnt; i++) {
                g[i].u = v[i].u;
                g[i].v = v[i].v;
                g[i].c = Col2(c);
                g[i].pos = v[i].pos;
            }
            sceGuDrawArray(4, 0x19F, last, 0, g);
            break;
        }
        case 2: {
            int cnt = Trail_BuildTexVertices(o, v, c, n);
            g = (G24 *)sceGuGetMemory(cnt * sizeof(G24));
            for (i = 0; i < cnt; i++) {
                g->u = v->u;
                g->v = v->v;
                g->c = Col(c);
                g->pos = v->pos;
            }
            sceGuDrawArray(4, 0x19F, cnt, 0, g);
            break;
        }
        }
    }
    EffectHeap_Free(v);
}
