#include "game/actor_funcs.h"
#include "game/field_scene.h"
#include "game/field_funcs.h"
#include "game/psp_funcs.h"
#include "game/model_funcs.h"
#include "game/area_funcs.h"
#include "game/vfpu_funcs.h"
#include "game/battle_effect_funcs.h"

extern "C" {
extern const double D_089A8078;
void Gfx_DrawDisc(int, float, Vec3WA *, int, int, int);

void Actor_DrawBlobShadow(Actor *actor, int setState, float y)
{
    int color = 0xFF502800;
    int area = -1;
    int battleField = BattleEffect_GetFieldId();
    if (battleField >= 0)
        area = battleField;
    else {
        FieldScene *field = (FieldScene *)Field_Get();
        if (field)
            area = field->areaId;
    }
    int areaColor = Area_GetColor(area);
    int none = -1;
    if (areaColor == none)
        return;
    if (areaColor)
        color = areaColor;
    int status = 0;
    Vec3WA position;
    Mat4A matrix;
    if (setState) {
        status = (int)sceGuGetAllStatus();
        sceGuDisable(9);
        sceGuDisable(5);
        sceGuBlendFunc(0, 2, 3, 0, 0);
        sceGuTexFunc(0, 1);
        sceGuSetStatus(7, 0);
        sceGuEnable(1);
        sceGuDepthMask(1);
        Vfpu_Mat4Identity(&matrix);
        sceGuSetMatrix(2, &matrix);
        sceGuAmbient((int *)-1);
    }
    Model_GetWorldMatrixById(&actor->model, 0, &matrix);
    position.x = matrix.m[12];
    position.y = y;
    position.z = matrix.m[14];
    position.y += 0.01f;
    int alpha = (float)(unsigned int)((color >> 24) & 0xFF) * ((float)actor->model.alpha / 255.0f);
    int faded = (alpha & 0xFF) << 24 | ((color >> 16) & 0xFF) << 16 | ((color >> 8) & 0xFF) << 8 | (color & 0xFF);
    Gfx_DrawDisc(0, actor->settings->radius * 0.5f / D_089A8078, &position, 12, faded, 0);
    if (setState)
        sceGuSetAllStatus((void *)status);
}
}
