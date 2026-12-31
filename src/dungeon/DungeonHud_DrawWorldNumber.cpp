#include "game/addr.h"
#include "game/tex_ref.h"
#include "game/camera.h"
#include "game/vec.h"
#include "game/game_camera.h"
#include "game/dungeon_hud_funcs.h"
#include "game/vec3_funcs.h"
#include "game/vfpu_funcs.h"
#include "game/gfx_funcs.h"
#include "game/tex_bank_funcs.h"
#include "game/libc_funcs.h"
#include "game/camera_globals.h"
#include "game/camera_funcs.h"
extern "C" {
struct Save {
    char pad[0xEB4];
    short level;
};

extern Save g_Save;
#define Mix(a, c) ((a) << 24 | ((c) >> 16 & 0xFF) << 16 | ((c) >> 8 & 0xFF) << 8 | ((c) & 0xFF))

void DungeonHud_DrawWorldNumber(
    Addr unusedHud, Vec3WA *pos, int unused1, int unused2, int unused3, int unused4, Addr level, int alpha, float range)
{
    Vec3WA turned, screenPos, offset;
    int back[3];
    int fore[3];
    char buf[4];
    int digitImages[10];
    Vec3WA projected;
    Vec4A out, in;
    back[0] = 0xFF2D00E9;
    back[1] = 0xFF00E1E9;
    back[2] = 0xFFE9A000;
    Camera *camera = &g_Camera->camera;
    fore[0] = 0xFF3E008B;
    fore[1] = 0xFF004659;
    fore[2] = 0xFF3E008B;
    Vec4A *view = (Vec4A *)Camera_GetView(camera);
    in.x = pos->x;
    in.y = pos->y;
    in.z = pos->z;
    in.w = 1.0f;
    Vfpu_Mat4TransformVec4(&out, view, &in);
    if (out.w != 0.0f) {
        projected.x = out.x / out.w;
        projected.y = out.y / out.w;
        projected.z = out.z / out.w;
    } else {
        projected.x = out.x;
        projected.y = out.y;
        projected.z = out.z;
    }
    range -= projected.z;
    if (range < 0.0f)
        return;
    Addr lead = level - g_Save.level;
    int danger = 0;
    if (lead < 4)
        danger = lead < -1 ? 2 : 1;
    offset.x = 0.35f;
    offset.y = 0.0f;
    offset.z = 0.0f;
    Vec3_RotateY((Vec3 *)&turned, (Vec3 *)&offset, -Camera_GetYaw(camera));
    offset = turned;
    screenPos.x = pos->x + offset.x;
    screenPos.y = pos->y + 1.7f;
    screenPos.z = pos->z + offset.z;
    Camera_Project(camera, (Vec3 *)&screenPos, (Vec3 *)&screenPos);
    TexRef *texture = TexBank_GetImage(0x19006F);
    if (texture) {
        float x = screenPos.x + texture->halfWidth;
        float y = screenPos.y + texture->halfHeight;
        Gfx_DrawSprite(x, y, 1.0f, 1.0f, 0.0f, Mix(alpha, back[danger]), 0x100, 0, 0x19006F, 0, 5);
    }
    texture = TexBank_GetImage(0x19006E);
    if (texture) {
        float x = screenPos.x + texture->halfWidth + 3.0f;
        float y = screenPos.y + texture->halfHeight + 10.0f;
        Gfx_DrawSprite(x, y, 1.0f, 1.0f, 0.0f, Mix(alpha, fore[danger]), 0, 0, 0x19006E, 0, 5);
    }
    texture = TexBank_GetImage(0x190070);
    if (texture) {
        float x = screenPos.x + texture->halfWidth + 10.0f;
        float y = screenPos.y + texture->halfHeight + 14.0f;
        Gfx_DrawSprite(x, y, 1.0f, 1.0f, 0.0f, Mix(alpha, fore[danger]), 0, 0, 0x190070, 0, 5);
    }
    digitImages[0] = 0x190071;
    digitImages[1] = 0x190072;
    digitImages[2] = 0x190073;
    digitImages[3] = 0x190074;
    digitImages[4] = 0x190075;
    digitImages[5] = 0x190076;
    digitImages[6] = 0x190077;
    digitImages[7] = 0x190078;
    digitImages[8] = 0x190079;
    digitImages[9] = 0x19007A;
    int length = sprintf(buf, "%d", level);
    for (int i = 0; i < length; i++) {
        float digitX = length == 1 ? 27.0f : (float)(21 + i * 12);
        float x = digitX + screenPos.x + 8.0f;
        float y = 8.0f;
        y = y + screenPos.y + 8.0f;
        Gfx_DrawSprite(x, y, 1.0f, 1.0f, 0.0f, Mix(alpha, fore[danger]), 0, 0, digitImages[buf[i] - '0'], 0, 5);
    }
}
}
