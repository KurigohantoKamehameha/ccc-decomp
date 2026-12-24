#include "game/actor_funcs.h"
#include "game/field_scene.h"

extern "C" {
extern const double D_089A8078;
int BattleEffect_GetFieldId(void);
FieldScene *Field_Get(void);
int Area_GetColor(int);
int sceGuGetAllStatus(void);
void sceGuDisable(int);
void sceGuBlendFunc(int, int, int, int, int);
void sceGuTexFunc(int, int);
void sceGuSetStatus(int, int);
void sceGuEnable(int);
void sceGuDepthMask(int);
void Vfpu_Mat4Identity(Mat4A *);
void sceGuSetMatrix(int, Mat4A *);
void sceGuAmbient(int);
void Model_GetWorldMatrixById(Model *, int, Mat4A *);
void Gfx_DrawDisc(int, float, Vec3WA *, int, int, int);
void sceGuSetAllStatus(int);

void Actor_DrawBlobShadow(Actor *actor, int setState, float y)
{
    int color = 0xFF502800;
    int area = -1;
    int battleField = BattleEffect_GetFieldId();
    if (battleField >= 0)
        area = battleField;
    else {
        FieldScene *field = Field_Get();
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
        status = sceGuGetAllStatus();
        sceGuDisable(9);
        sceGuDisable(5);
        sceGuBlendFunc(0, 2, 3, 0, 0);
        sceGuTexFunc(0, 1);
        sceGuSetStatus(7, 0);
        sceGuEnable(1);
        sceGuDepthMask(1);
        Vfpu_Mat4Identity(&matrix);
        sceGuSetMatrix(2, &matrix);
        sceGuAmbient(-1);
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
        sceGuSetAllStatus(status);
}
}
