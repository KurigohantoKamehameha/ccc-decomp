#include "game/render_task.h"
#include "game/vec.h"
#include "game/mob_layout.h"
extern "C" { void *memcpy(void *, const void *, unsigned); void *memset(void *, int, unsigned); void Vfpu_Mat4Identity(Mat4A *); void Vfpu_Mat4Mul(Mat4A *, Mat4A *, Mat4A *); void func_08998CAC(Mat4A *, Mat4A *, Vec4A *); void sceVfpuMatrix4RotX(Mat4A *, Mat4A *, float); void sceVfpuMatrix4RotY(Mat4A *, Mat4A *, float); void sceVfpuMatrix4RotZ(Mat4A *, Mat4A *, float); }

struct Kf { int time; float x, y, scaleX, scaleY, rotX, rotY, rotZ; int f20, f24, color, f2C, flags; };

struct Cam { float scale; char p4[0xC]; Vec2A pos; };
struct Own { unsigned flags; int frame; char p8[20]; MobLayout *data; int f20; char *param; char p28[16]; float baseX; char p3c[28]; float baseY; char p5c[28]; float baseZ; char p7c[292]; Mat4A mat; };
extern "C" { extern Cam *g_LayoutCamera; extern Mat4A g_LayoutCameraMatrix; void Mob_Update(void *); void RenderTask_BuildMatrix(MobLayout *, int, RenderTask *, Mat4A *); }
inline Vec2A Sub2(const Vec2A &a, const Cam *b) { Vec2A r; r.x = a.x - b->pos.x; r.y = a.y - b->pos.y; return r; }
extern "C" int MobTask_Update(MobLayout *l, Own *o)
{
    MobLayout *s = o->data;
    if (o->frame == -1) return 1;
    Mat4A a, b;
    Kf *kf = ((Kf *)s->keys);
    char *mob = o->param;
    Mat4A *mat = &o->mat;
    if (mob) {
        memcpy(&b, mat, 0x40);
        if (o->flags & 0x20) {
            Vec2A p;
            p.x = b.m[12];
            p.y = b.m[13];
            p = Sub2(p, g_LayoutCamera);
            b.m[12] = p.x;
            b.m[13] = p.y;
            if (g_LayoutCamera->scale != 1.0f) Vfpu_Mat4Mul(&b, &g_LayoutCameraMatrix, &b);
        }
        Mob_Update(mob);
        memcpy(&a, mob + 0x40, 0x40);
        Vfpu_Mat4Mul(&a, &b, &a);
    } else {
        memcpy(&a, mat, 0x40);
    }
    for (int i = 0; i < s->count; i++) {
        RenderTask *it = &((RenderTask *)s->parts)[i];
        if (!(it->flags & 1)) continue;
        Mat4A *pm;
        if (it->link != -1) {
            RenderTask *par = &((RenderTask *)l->parts)[it->link];
            pm = ((Mat4A *)&par->matrix);
            if (it->flags & 0x400) it->frame = par->frame;
            if (kf) kf[i].flags |= 0x10000;
        } else {
            pm = 0;
        }
        RenderTask_BuildMatrix(s, i, it, pm);
        if (o->flags & 0x800) {
            Mat4A c;
            memcpy(&c, mat, 0x40);
            memcpy(&a, ((Mat4A *)&it->matrix), 0x40);
            Vfpu_Mat4Mul(&a, &c, &a);
            memcpy(((Mat4A *)&it->matrix), &a, 0x40);
        }
        if (it->link != -1) {
            ((RenderTask *)l->parts)[it->link].position[0].base = a.m[12];
            ((RenderTask *)l->parts)[it->link].position[1].base = a.m[13];
            ((RenderTask *)l->parts)[it->link].position[2].base = a.m[14];
        }
    }
    o->baseX = a.m[12];
    o->baseY = a.m[13];
    o->baseZ = a.m[14];
    return 1;
}