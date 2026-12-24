#include "game/tex_ref.h"
#include "game/camera.h"
#include "game/vec.h"
#include "game/game_camera.h"
extern "C" {

struct Save {
    char pad[0xEB4];
    short level;
};

extern GameCamera *g_Camera;
extern Save g_Save;
extern const char D_089BBE90[1];
Vec4A *Camera_GetView(Camera *);
void Vfpu_Mat4TransformVec4(Vec4A *, Vec4A *, Vec4A *);
float Camera_GetYaw(Camera *);
void Vec3_RotateY(Vec3WA *, Vec3WA *, float);
void Camera_Project(Camera *, Vec3WA *, Vec3WA *);
TexRef *TexBank_GetImage(int);
int Gfx_DrawSprite(int, int, int, int, int, int, float, float, float, float, float);
int sprintf(char *, const char *, ...);
#define Mix(a, c) ((a) << 24 | ((c) >> 16 & 0xFF) << 16 | ((c) >> 8 & 0xFF) << 8 | ((c) & 0xFF))

void DungeonHud_DrawWorldNumber(int a, Vec3WA *pos, int c, int d, int e, int f, int num, int alpha, float range)
{
    Vec3WA tmp, p, v;
    int back[3];
    int fore[3];
    char buf[4];
    int dig[10];
    Vec3WA scr;
    Vec4A out, in;
    back[0] = 0xFF2D00E9;
    back[1] = 0xFF00E1E9;
    back[2] = 0xFFE9A000;
    Camera *cam = ((Camera *)&g_Camera->camera);
    fore[0] = 0xFF3E008B;
    fore[1] = 0xFF004659;
    fore[2] = 0xFF3E008B;
    Vec4A *view = Camera_GetView(cam);
    in.x = pos->x;
    in.y = pos->y;
    in.z = pos->z;
    in.w = 1.0f;
    Vfpu_Mat4TransformVec4(&out, view, &in);
    if (out.w != 0.0f) {
        scr.x = out.x / out.w;
        scr.y = out.y / out.w;
        scr.z = out.z / out.w;
    } else {
        scr.x = out.x;
        scr.y = out.y;
        scr.z = out.z;
    }
    range -= scr.z;
    if (range < 0.0f)
        return;
    int diff = num - g_Save.level;
    int lv = 0;
    if (diff < 4)
        lv = diff < -1 ? 2 : 1;
    v.x = 0.35f;
    v.y = 0.0f;
    v.z = 0.0f;
    Vec3_RotateY(&tmp, &v, -Camera_GetYaw(cam));
    v = tmp;
    p.x = pos->x + v.x;
    p.y = pos->y + 1.7f;
    p.z = pos->z + v.z;
    Camera_Project(cam, &p, &p);
    TexRef *t = TexBank_GetImage(0x19006F);
    if (t) {
        float x = p.x + t->halfWidth;
        float y = p.y + t->halfHeight;
        Gfx_DrawSprite(Mix(alpha, back[lv]), 0x100, 0, 0x19006F, 0, 5, x, y, 1.0f, 1.0f, 0.0f);
    }
    t = TexBank_GetImage(0x19006E);
    if (t) {
        float x = p.x + t->halfWidth + 3.0f;
        float y = p.y + t->halfHeight + 10.0f;
        Gfx_DrawSprite(Mix(alpha, fore[lv]), 0, 0, 0x19006E, 0, 5, x, y, 1.0f, 1.0f, 0.0f);
    }
    t = TexBank_GetImage(0x190070);
    if (t) {
        float x = p.x + t->halfWidth + 10.0f;
        float y = p.y + t->halfHeight + 14.0f;
        Gfx_DrawSprite(Mix(alpha, fore[lv]), 0, 0, 0x190070, 0, 5, x, y, 1.0f, 1.0f, 0.0f);
    }
    dig[0] = 0x190071;
    dig[1] = 0x190072;
    dig[2] = 0x190073;
    dig[3] = 0x190074;
    dig[4] = 0x190075;
    dig[5] = 0x190076;
    dig[6] = 0x190077;
    dig[7] = 0x190078;
    dig[8] = 0x190079;
    dig[9] = 0x19007A;
    int n = sprintf(buf, D_089BBE90, num);
    for (int i = 0; i < n; i++) {
        float ox = n == 1 ? 27.0f : (float)(21 + i * 12);
        float x = ox + p.x + 8.0f;
        float y = 8.0f;
        y = y + p.y + 8.0f;
        Gfx_DrawSprite(Mix(alpha, fore[lv]), 0, 0, dig[buf[i] - '0'], 0, 5, x, y, 1.0f, 1.0f, 0.0f);
    }
}
}
