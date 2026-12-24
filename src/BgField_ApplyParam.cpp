#include "game/save.h"
#include "game/vec.h"
#include "game/bg_field.h"
#include "game/screen_filter.h"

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

int Field_FindParam(int, Info *);
ScreenFilter *ScreenFilter_Get(void);
void *memcpy(void *, const void *, unsigned int);

void BgField_ApplyParam(BgField *o, int id)
{
    Info info;
    ScreenFilter *x;
    if (!Field_FindParam(id, &info))
        return;
    if (info.bloomOn) {
        g_GameState.screenParams[0] = info.bloomOn;
        g_GameState.screenParams[1] = info.bloomBrightness;
        g_GameState.screenParams[2] = info.bloomSmoothing;
        g_GameState.screenParams[3] = info.bloomAlpha;
    }
    if (info.filterOn && (x = ScreenFilter_Get()) != 0) {
        x->on = info.filterOn;
        x->blend = info.filterBlend;
        memcpy(x->colors, info.filterColors, sizeof(x->colors));
    }
    if (info.lightOn) {
        o->lightOn = info.lightOn;
        o->lightDirection.x = info.lightDirection.x;
        o->lightDirection.y = info.lightDirection.y;
        o->lightDirection.z = info.lightDirection.z;
        o->lightPosition.x = info.lightPosition.x;
        o->lightPosition.y = info.lightPosition.y;
        o->lightPosition.z = info.lightPosition.z;
        o->shadowColor = info.shadowColor;
    }
    if (info.poisonOn) {
        o->poisonRate.x = info.poisonRate.x;
        o->poisonRate.y = info.poisonRate.y;
        o->poisonRate.z = info.poisonRate.z;
    }
}
}
