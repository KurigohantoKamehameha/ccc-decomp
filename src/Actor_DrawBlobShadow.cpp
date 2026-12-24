#include "game/vec.h"
#include "game/actor.h"
extern "C" {

struct Field { char p[0x50]; int id; };
int BattleEffect_GetFieldId(void);
Field *Field_Get(void);
int Area_GetColor(int);
int func_08996A84(void);
void func_0899699C(int);
void sceGuBlendFunc(int, int, int, int, int);
void sceGuTexFunc(int, int);
void sceGuDisable(int, int);
void sceGuEnable(int);
void sceGuDepthMask(int);
void Vfpu_Mat4Identity(Mat4A *);
void sceGuSetMatrix(int, Mat4A *);
void sceGuAmbient(int);
void Model_GetWorldMatrixById(void *, int, Mat4A *);
extern const double D_089A8078;
void Gfx_DrawDisc(int, float, Vec3WA *, int, int, int);
void sceGuSetAllStatus(int);
void Actor_DrawBlobShadow(Actor *actor, int state, float y)
{
    int color = 0xFF502800;
    int id = -1;
    int x = BattleEffect_GetFieldId();
    if (x >= 0)
        id = x;
    else {
        Field *f = Field_Get();
        if (f)
            id = f->id;
    }
    int c = Area_GetColor(id);
    int none = -1;
    if (c == none)
        return;
    if (c)
        color = c;
    int st = 0;
    Vec3WA p;
    Mat4A m;
    if (state) {
        st = func_08996A84();
        func_0899699C(9);
        func_0899699C(5);
        sceGuBlendFunc(0, 2, 3, 0, 0);
        sceGuTexFunc(0, 1);
        sceGuDisable(7, 0);
        sceGuEnable(1);
        sceGuDepthMask(1);
        Vfpu_Mat4Identity(&m);
        sceGuSetMatrix(2, &m);
        sceGuAmbient(-1);
    }
    Model_GetWorldMatrixById(((char *)&actor->resource), 0, &m);
    p.x = m.m[12];
    p.y = y;
    p.z = m.m[14];
    p.y += 0.01f;
    int al = (float)(unsigned int)((color >> 24) & 0xFF) * ((float)actor->resource.alpha / 255.0f);
    int col = (al & 0xFF) << 24 | ((color >> 16) & 0xFF) << 16 | ((color >> 8) & 0xFF) << 8 | (color & 0xFF);
    Gfx_DrawDisc(0, actor->settings->radius * 0.5f / D_089A8078, &p, 12, col, 0);
    if (state)
        sceGuSetAllStatus(st);
}
}
