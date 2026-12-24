#include "game/vec.h"
#include "game/actor.h"
struct Mat { Vec3A x, y, z, w; };
union Cu { struct { unsigned char r, g, b, a; } c; int v; };
struct Area { int type, color; char p8[8]; Vec3A lo, hi, pos; float rot; };
struct Areas { int n; char p4[0xC]; Area l[1]; };
struct Obj { char p0[0xEC]; int flags; };

extern "C" { int Field_IsActive(void); Areas *BgField_GetLightBox(void); void Actor_GetPos(Actor *, Vec3A *); void Vfpu_Mat4Identity(Mat *); void sceVfpuMatrix4RotY(Mat *, Mat *, float); void func_08998CAC(Mat *, Mat *, Vec3A *); int Box_ContainsPoint(Vec3A *, Vec3A *, Vec3A *, Mat *); int Event_IsActive(void); Obj *FieldObj_FindNearest(Vec3A *, int, int, float *); int BgField_GetBaseAmbient(void); }
inline void SetColor(Actor *a, int color) { a->resource.flags |= 0x80; a->resource.color = color; }
extern "C" void Actor_UpdateLightTint(Actor *actor)
{
    bool hit = false;
    float k;
    int to;
    if (!Field_IsActive()) return;
    if (actor->tintMode) return;
    Vec3A pos;
    float dist;
    int cur = actor->resource.color, aw = cur;
    if (BgField_GetLightBox()) {
        Areas *g = BgField_GetLightBox();
        int n = g->n;
        if (n > 0) {
            Actor_GetPos(actor, &pos);
            Area *e = g->l;
            for (int i = 0; i < n; i++, e++) {
                if (e->type > 0 && e->type < 2) {
                    Mat m;
                    Vfpu_Mat4Identity(&m);
                    sceVfpuMatrix4RotY(&m, &m, e->rot);
                    func_08998CAC(&m, &m, &e->pos);
                    if (Box_ContainsPoint(&pos, &e->lo, &e->hi, &m)) {
                        aw = e->color;
                        hit = true;
                    }
                }
            }
        }
    }
    if ((actor->options & 0x8000) && !Event_IsActive()) {
        Cu c;
        int t = actor->safeTime % 40;
        if (t < 20) {
            k = t / 20.0f;
            to = 0xFF969696;
        } else {
            k = 1.0f - (t - 20) / 20.0f;
            to = 0xFF00C8C8;
        }
        k *= 0.15f;
        c.c.r = (int)((unsigned)(cur >> 0 & 0xFF) + (int)((to >> 0 & 0xFF) - (unsigned)(cur >> 0 & 0xFF)) * k);
        c.c.g = (int)((unsigned)(cur >> 8 & 0xFF) + (int)((to >> 8 & 0xFF) - (unsigned)(cur >> 8 & 0xFF)) * k);
        c.c.b = (int)((unsigned)(cur >> 16 & 0xFF) + (int)((to >> 16 & 0xFF) - (unsigned)(cur >> 16 & 0xFF)) * k);
        c.c.a = 255;
        SetColor(actor, c.v);
    } else {
        Cu c;
        int ok = 1;
        Obj *o = FieldObj_FindNearest(((Vec3A *)&actor->position), 0x40001000, 0x10000, &dist);
        if (o) {
            int fl = o->flags;
            if ((fl & 0x1000) && (fl & 0x20)) ok = 0;
            else if ((fl & 0x40000000) && !(fl & 0x20)) ok = 0;
            if (dist < 1.25f && ok) {
                if (fl & 0x1000) to = 0xFFDCDCDC; else to = 0xFF9BDCDC;
                c.c.r = (int)((unsigned)(cur >> 0 & 0xFF) + (int)((to >> 0 & 0xFF) - (unsigned)(cur >> 0 & 0xFF)) * 0.15f);
                c.c.g = (int)((unsigned)(cur >> 8 & 0xFF) + (int)((to >> 8 & 0xFF) - (unsigned)(cur >> 8 & 0xFF)) * 0.15f);
                c.c.b = (int)((unsigned)(cur >> 16 & 0xFF) + (int)((to >> 16 & 0xFF) - (unsigned)(cur >> 16 & 0xFF)) * 0.15f);
                c.c.a = 255;
                SetColor(actor, c.v);
                goto out;
            }
        }
        if (hit) {
            if (aw != cur) {
                to = aw;
                c.c.r = (int)((unsigned)(cur >> 0 & 0xFF) + (int)((to >> 0 & 0xFF) - (unsigned)(cur >> 0 & 0xFF)) * 0.15f);
                c.c.g = (int)((unsigned)(cur >> 8 & 0xFF) + (int)((to >> 8 & 0xFF) - (unsigned)(cur >> 8 & 0xFF)) * 0.15f);
                c.c.b = (int)((unsigned)(cur >> 16 & 0xFF) + (int)((to >> 16 & 0xFF) - (unsigned)(cur >> 16 & 0xFF)) * 0.15f);
                c.c.a = 255;
                SetColor(actor, c.v);
            }
        } else if (cur != BgField_GetBaseAmbient()) {
            int w = BgField_GetBaseAmbient();
            c.c.r = (int)((unsigned)(cur >> 0 & 0xFF) + (int)((w >> 0 & 0xFF) - (unsigned)(cur >> 0 & 0xFF)) * 0.15f);
            c.c.g = (int)((unsigned)(cur >> 8 & 0xFF) + (int)((w >> 8 & 0xFF) - (unsigned)(cur >> 8 & 0xFF)) * 0.15f);
            c.c.b = (int)((unsigned)(cur >> 16 & 0xFF) + (int)((w >> 16 & 0xFF) - (unsigned)(cur >> 16 & 0xFF)) * 0.15f);
            c.c.a = 255;
            SetColor(actor, c.v);
        }
    }
    out:;
}
