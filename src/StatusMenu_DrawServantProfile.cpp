#include "game/layout.h"

extern "C" {
struct __attribute__((aligned(16))) V { float x, y; int z, w; V() {} V(float a, float b) { x = a; y = b; } };
union Color { int word; unsigned char rgba[4]; };
struct Surf { V pos; char p[0x10]; int color; char q[0x10]; int f34; char r[0x18]; };
struct Para { char p[0x48]; int f48, f4C, f50, f54, f58, f5C, f60, f64; short f68; };
struct Save { char p[8]; int f8, fC; char q[0x14]; int f24, f28; char r[0xE84]; Para fEB0; };
struct S { char p[0x50]; char lay[0x630]; Surf s680[5]; char q[0x190]; Surf s9A0, s9F0, sA40; char gA90[0x40], gAD0[0x4B0]; char fF80[0x28]; int fFA8; };
extern Save g_Save; extern int D_08A2E280; extern V D_08A2E290, g_LayoutTextScale; extern int D_089BB1FC[9], D_089BAD08[1], D_089BB21C[1];
extern const char *D_08A291C0, *D_08A291C4, *D_08A291C8, *D_08A291CC, *D_08A291D0, *D_08A291D4, *D_08A291D8, *D_08A291DC, *D_08A291E0, *D_08A291E4, *D_08A291E8;
int StatusMenu_GetServantTextId(S *, int, int); int Layout_FindPart(void *, const char *); void Layout_GetPartPos(void *, int, V *); Color Layout_GetPartColorNamed(void *, const char *); void Number_DrawEx(int *, V *, V *, int, int, int, int, int, int, bool, int); void Gauge_SetPos(void *, V *); void Gauge_SetColor(void *, Color); void Gauge_SetRate(void *, float); int EnemyId_GetBand(int); void Surface_SetResource(Surf *, int); const char *Chunk_Find(void *, int); void Layout_DrawText(void *, V *, V *, const char *, int, int, int);
}
inline int Shade(Color &c) { return c.rgba[1] << 8 | c.rgba[0] | c.rgba[2] << 16 | (c.rgba[3] < 0x96 ? c.rgba[3] << 24 : 0x96000000); }
inline unsigned int Clamp(int v, unsigned int lo, unsigned int hi) { bool b = v < (int)lo; unsigned int r; if (b) r = lo; else { r = hi; r = r < (unsigned int)v ? r : v; } return r; }
inline unsigned int Rank(int n) { return Clamp(EnemyId_GetBand(n), 0, 8); }
inline void SetA(Surf *s, int c) { int k = s->color; s->color = (((c >> 24) & 0xFF) << 24) | (((k >> 16) & 0xFF) << 16) | (((k >> 8) & 0xFF) << 8) | (k & 0xFF); }
extern "C" void StatusMenu_DrawServantProfile(S *s)
{
S *o = s;
Save *g = &g_Save;
StatusMenu_GetServantTextId(s, g->f24, g->f28);
Para *t = &g->fEB0;
    if (!D_08A2E280) {
        D_08A2E280 = 1;
        D_08A2E290.x = 12.0f;
        D_08A2E290.y = 12.0f;
    }
    {
        int now = t->f50;
        {
            V p(0.0f, 0.0f);
            Layout_GetPartPos(o->lay, Layout_FindPart(o->lay, D_08A291C4), &p);
            p.y += 2.0f;
            p.x -= D_08A2E290.x * 2.0f;
            p.x -= 4.0f;
            Color c = Layout_GetPartColorNamed(o->lay, D_08A291C4);
            Number_DrawEx(D_089BAD08, &D_08A2E290, &p, now, 3, 0, c.word, 1, 15, 1, Shade(c));
        }
        {
            V p(0.0f, 0.0f);
            Layout_GetPartPos(o->lay, Layout_FindPart(o->lay, D_08A291C8), &p);
            Color c = Layout_GetPartColorNamed(o->lay, D_08A291C8);
            o->s9A0.pos = p;
            o->s9A0.color = c.word;
        }
        int max = t->f48;
        {
            V p(0.0f, 0.0f);
            Layout_GetPartPos(o->lay, Layout_FindPart(o->lay, D_08A291CC), &p);
            p.x -= D_08A2E290.x * 2.0f;
            p.x += 8.0f;
            p.y += 2.0f;
            Color c = Layout_GetPartColorNamed(o->lay, D_08A291CC);
            Number_DrawEx(D_089BAD08, &D_08A2E290, &p, max, 3, 1, c.word, 1, 15, 1, Shade(c));
        }
        V p(0.0f, 0.0f);
        Layout_GetPartPos(o->lay, Layout_FindPart(o->lay, D_08A291C0), &p);
        Color c = Layout_GetPartColorNamed(o->lay, D_08A291C0);
        Gauge_SetPos(o->gA90, &p);
 Gauge_SetColor(o->gA90, c);
 float r; if (max <= 0) r = 0.0f; else r = (float)now / max; Gauge_SetRate(o->gA90, r);
    }
    {
        {
            V p(0.0f, 0.0f);
            Layout_GetPartPos(o->lay, Layout_FindPart(o->lay, D_08A291D4), &p);
            o->s9F0.pos = p;
            Color c = Layout_GetPartColorNamed(o->lay, D_08A291D4);
            o->s9F0.color = c.word;
        }
        int now = t->f54;
        {
            V p(0.0f, 0.0f);
            Layout_GetPartPos(o->lay, Layout_FindPart(o->lay, D_08A291D8), &p);
            p.y += 2.0f;
            p.x -= D_08A2E290.x * 2.0f;
            p.x -= 4.0f;
            Color c = Layout_GetPartColorNamed(o->lay, D_08A291D8);
            Number_DrawEx(D_089BAD08, &D_08A2E290, &p, now, 3, 0, c.word, 1, 15, 1, Shade(c));
        }
        int max = t->f4C;
        {
            V p(0.0f, 0.0f);
            Layout_GetPartPos(o->lay, Layout_FindPart(o->lay, D_08A291DC), &p);
            p.y += 2.0f;
            p.x -= D_08A2E290.x * 2.0f;
            p.x -= 4.0f;
            Color c = Layout_GetPartColorNamed(o->lay, D_08A291DC);
            Number_DrawEx(D_089BAD08, &D_08A2E290, &p, max, 3, 0, c.word, 1, 15, 1, Shade(c));
        }
        V p(0.0f, 0.0f);
        Layout_GetPartPos(o->lay, Layout_FindPart(o->lay, D_08A291D0), &p);
        Color c = Layout_GetPartColorNamed(o->lay, D_08A291D0);
        Gauge_SetPos(o->gAD0, &p);
 Gauge_SetColor(o->gAD0, c);
 float r; if (max <= 0) r = 0.0f; else r = (float)now / max; Gauge_SetRate(o->gAD0, r);
    }
    { unsigned int k = Rank(t->f58); Surface_SetResource(&o->s680[0], D_089BB1FC[k]); }
    { unsigned int k = Rank(t->f5C); Surface_SetResource(&o->s680[1], D_089BB1FC[k]); }
    { unsigned int k = Rank(t->f60); Surface_SetResource(&o->s680[2], D_089BB1FC[k]); }
    { unsigned int k = Rank(t->f64); Surface_SetResource(&o->s680[3], D_089BB1FC[k]); }
    { unsigned int k = Rank(t->f68); Surface_SetResource(&o->s680[4], D_089BB1FC[k]); }
    {
        V u;
        V p(0.0f, 0.0f);
        Layout_GetPartPos(o->lay, Layout_FindPart(o->lay, D_08A291E0), &p);
        p.y += 2.0f;
        Color c = Layout_GetPartColorNamed(o->lay, D_08A291E0);
        Color d = c;
        if (d.rgba[3] > 0x96) d.rgba[3] = 0x96;
        V z(12.0f, 12.0f);
        p.x -= z.x * 1.5f;
        Number_DrawEx(D_089BB21C, &z, &p, t->f58, 2, 0, c.word, 1, 15, 1, d.word);
        p.y += 22.0f;
        Number_DrawEx(D_089BB21C, &z, &p, t->f5C, 2, 0, c.word, 1, 15, 1, d.word);
        p.y += 22.0f;
        Number_DrawEx(D_089BB21C, &z, &p, t->f60, 2, 0, c.word, 1, 15, 1, d.word);
        p.y += 22.0f;
        Number_DrawEx(D_089BB21C, &z, &p, t->f64, 2, 0, c.word, 1, 15, 1, d.word);
        p.y += 22.0f;
        Number_DrawEx(D_089BB21C, &z, &p, t->f68, 2, 0, c.word, 1, 15, 1, d.word);
        p.y += 22.0f;
    }
    {
        V p(0.0f, 0.0f);
        Layout_GetPartPos(o->lay, Layout_FindPart(o->lay, D_08A291E4), &p);
        Color c = Layout_GetPartColorNamed(o->lay, D_08A291E4);
        o->sA40.pos = p;
        SetA(&o->sA40, c.word);
    }
    {
        V p(0.0f, 0.0f);
        Layout_GetPartPos(o->lay, Layout_FindPart(o->lay, D_08A291E8), &p);
        Color c = Layout_GetPartColorNamed(o->lay, D_08A291E8);
        c.rgba[0] = 0xF0;
        c.rgba[1] = 0xF0;
        c.rgba[2] = 0xF0;
        int id = -1;
        if (o->fFA8 == 0) {
            switch (g->f8) {
            case 0:
                id = g->fC + 0x64;
                break;
            case 1:
                id = g->fC + 0x68;
                break;
            }
        } else if (o->fFA8 == 1) {
            switch (g->f24) {
            case 17:
                id = g->f28;
                break;
            case 18:
                id = g->f28 + 5;
                break;
            case 19:
                id = g->f28 + 10;
                break;
            case 20:
                id = g->f28 + 15;
                break;
            case 38:
                id = 20;
                break;
            }
        }
        const char *text = Chunk_Find(o->fF80, id);
        if (text) Layout_DrawText(o->lay, &p, &g_LayoutTextScale, text, c.word, 16, 3);
    }
}
