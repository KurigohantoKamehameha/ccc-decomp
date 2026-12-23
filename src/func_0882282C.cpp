#include "game/vec.h"

struct Mat { Vec3A x, y, z, w; };
union Cu { struct { unsigned char r, g, b, a; } c; int v; };
struct Area { int type, color; char p8[8]; Vec3A lo, hi, pos; float rot; };
struct Areas { int n; char p4[0xC]; Area l[1]; };
struct Obj { char p0[0xEC]; int fEC; };
struct Model { int flags; char q[0x1DC]; int color; void Set(int c) { flags |= 0x80; color = c; } };
struct Actor { char p00[0x3C]; int f3C; char p40[0xA4]; int fE4; char pE8[0x308]; Model m; char p5D4[0x44C]; Vec3A pos; char pA30[0x1130]; int f1B60; };
extern "C" { int func_089681BC(void); Areas *func_08961BA8(void); void Actor_GetPos(Actor *, Vec3A *); void Vfpu_Mat4Identity(Mat *); void sceVfpuMatrix4RotY(Mat *, Mat *, float); void func_08998CAC(Mat *, Mat *, Vec3A *); int func_088F3CD8(Vec3A *, Vec3A *, Vec3A *, Mat *); int func_08805724(void); Obj *func_088DBA64(Vec3A *, int, int, float *); int func_08961C98(void); }
extern "C" void func_0882282C(Actor *a)
{
    bool hit = false;
    float k;
    int to;
    if (!func_089681BC()) return;
    if (a->f1B60) return;
    Vec3A pos;
    float dist;
    int cur = a->m.color, aw = cur;
    if (func_08961BA8()) {
        Areas *g = func_08961BA8();
        int n = g->n;
        if (n > 0) {
            Actor_GetPos(a, &pos);
            Area *e = g->l;
            for (int i = 0; i < n; i++, e++) {
                if (e->type > 0 && e->type < 2) {
                    Mat m;
                    Vfpu_Mat4Identity(&m);
                    sceVfpuMatrix4RotY(&m, &m, e->rot);
                    func_08998CAC(&m, &m, &e->pos);
                    if (func_088F3CD8(&pos, &e->lo, &e->hi, &m)) {
                        aw = e->color;
                        hit = true;
                    }
                }
            }
        }
    }
    if ((a->f3C & 0x8000) && !func_08805724()) {
        Cu c;
        int t = a->fE4 % 40;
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
        a->m.Set(c.v);
    } else {
        Cu c;
        int ok = 1;
        Obj *o = func_088DBA64(&a->pos, 0x40001000, 0x10000, &dist);
        if (o) {
            int fl = o->fEC;
            if ((fl & 0x1000) && (fl & 0x20)) ok = 0;
            else if ((fl & 0x40000000) && !(fl & 0x20)) ok = 0;
            if (dist < 1.25f && ok) {
                if (fl & 0x1000) to = 0xFFDCDCDC; else to = 0xFF9BDCDC;
                c.c.r = (int)((unsigned)(cur >> 0 & 0xFF) + (int)((to >> 0 & 0xFF) - (unsigned)(cur >> 0 & 0xFF)) * 0.15f);
                c.c.g = (int)((unsigned)(cur >> 8 & 0xFF) + (int)((to >> 8 & 0xFF) - (unsigned)(cur >> 8 & 0xFF)) * 0.15f);
                c.c.b = (int)((unsigned)(cur >> 16 & 0xFF) + (int)((to >> 16 & 0xFF) - (unsigned)(cur >> 16 & 0xFF)) * 0.15f);
                c.c.a = 255;
                a->m.Set(c.v);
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
                a->m.Set(c.v);
            }
        } else if (cur != func_08961C98()) {
            int w = func_08961C98();
            c.c.r = (int)((unsigned)(cur >> 0 & 0xFF) + (int)((w >> 0 & 0xFF) - (unsigned)(cur >> 0 & 0xFF)) * 0.15f);
            c.c.g = (int)((unsigned)(cur >> 8 & 0xFF) + (int)((w >> 8 & 0xFF) - (unsigned)(cur >> 8 & 0xFF)) * 0.15f);
            c.c.b = (int)((unsigned)(cur >> 16 & 0xFF) + (int)((w >> 16 & 0xFF) - (unsigned)(cur >> 16 & 0xFF)) * 0.15f);
            c.c.a = 255;
            a->m.Set(c.v);
        }
    }
    out:;
}
