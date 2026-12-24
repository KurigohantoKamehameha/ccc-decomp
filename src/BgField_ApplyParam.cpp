#include "game/save.h"
#include "game/vec.h"
#include "game/bg_field.h"
#include "game/screen_filter.h"
#include "game/bg_field_funcs.h"
#include "game/field_funcs.h"
#include "game/libc_funcs.h"
#include "game/screen_filter_funcs.h"

extern "C" {
typedef struct Info {
    int id;
    int bloomBrightness;
    int bloomSmoothing;
    int bloomAlpha;
    unsigned char bloomOn;
    char pad0[3];
    char filterColors[0x30];
    int filterBlend;
    unsigned char filterOn;
    char pad1[3];
    int shadowColor;
    Vec3 lightDirection;
    Vec3 lightPosition;
    unsigned char lightOn;
    char pad2[3];
    Vec3 poisonRate;
    int poisonOn;
} Info;

void BgField_ApplyParam(BgField *bgField, int id)
{
    Info info;
    ScreenFilter *x;
    if (!Field_FindParam(id, (FieldView *)&info))
        return;
    if (info.bloomOn) {
        g_GameState.screenParams[0] = info.bloomOn;
        g_GameState.screenParams[1] = info.bloomBrightness;
        g_GameState.screenParams[2] = info.bloomSmoothing;
        g_GameState.screenParams[3] = info.bloomAlpha;
    }
    if (info.filterOn && (x = (ScreenFilter *)ScreenFilter_Get()) != 0) {
        x->on = info.filterOn;
        x->blend = info.filterBlend;
        memcpy(x->colors, info.filterColors, sizeof(x->colors));
    }
    if (info.lightOn) {
        bgField->lightOn = info.lightOn;
        bgField->lightDirection.x = info.lightDirection.x;
        bgField->lightDirection.y = info.lightDirection.y;
        bgField->lightDirection.z = info.lightDirection.z;
        bgField->lightPosition.x = info.lightPosition.x;
        bgField->lightPosition.y = info.lightPosition.y;
        bgField->lightPosition.z = info.lightPosition.z;
        bgField->shadowColor = info.shadowColor;
    }
    if (info.poisonOn) {
        bgField->poisonRate.x = info.poisonRate.x;
        bgField->poisonRate.y = info.poisonRate.y;
        bgField->poisonRate.z = info.poisonRate.z;
    }
}
}
