#include "game/bg_field.h"
#include "game/bg_field_model.h"

struct Obj {
    int id, flags;
    BgFieldModel *entries;
    int map, partCollisions, collision, shadowCollision, shadowSeen;
    char pad20[0x60];
    int design, navigation, fogEnabled;
    unsigned int fogColor;
    float fogNear, fogFar;
    int f98, f9C, lightBox, lightOn, fA8, fAC;
    float lightDirX, lightDirY, lightDirZ, fBC;
    float lightPosX, lightPosY, lightPosZ, fCC;
    int shadowColor;
    char padD4[0xC];
    int waveOn;
    float waveAmplitude, waveSpeed;
    int dungeonAnimTime, dungeonAnimStep, waveColor, waveFlash;
    float waveFade, waveSteps, poisonRateX, poisonRateY, poisonRateZ;
    BgFieldPalette slots[5];
    int mainModels[3];
    int frontModels[9];
    int soundBanks;
    int soundBanksEnd;
    unsigned int soundBanksLimit;
    int paletteFrom, paletteTo, paletteTime, paletteDuration;
    char paletteFadeActive;
    char pad185[3];
    int colorFrom, colorTo, colorTime, colorDuration;
    char colorFadeActive;
    char pad199[3];
    int baseAmbient, modelCount, dungeonLevel, fieldLevel, residentKind, f1B0, trapEnterSub;
    char pad1B8[8];
    char pakPath[0x40];
};

extern "C" {
void *__vec_new(void *, int, int, void (*)(void *));
void PaletteList_Ctor(void *);
void *memset(void *, int, int);
void FieldModelSlot_Ctor(void *);
void BgField_ResetState(void *);
void BgField_ReserveParts(void *);
void BgField_ClearParts(void *);
void BgSoundBankList_Reserve(void *, int);
void BgModelList_Reserve(void *, int);
}

extern "C" Obj *BgField_Ctor(Obj *o)
{
    const int none = -1;
    int *p138, *p144, *p168;
    o->id = none;
    o->flags = 0;
    o->entries = 0;
    o->map = 0;
    o->partCollisions = 0;
    o->collision = 0;
    o->shadowCollision = 0;
    o->shadowSeen = 0;
    o->design = 0;
    o->navigation = 0;
    o->fogEnabled = 0;
    o->fogColor = 0xFFFFFFFF;
    o->fogNear = 0.0f;
    o->fogFar = 0.0f;
    o->f98 = 0;
    o->lightBox = 0;
    o->lightOn = 0;
    o->lightDirX = 0.0f;
    o->lightDirY = 0.0f;
    o->lightDirZ = 0.0f;
    o->lightPosX = 0.0f;
    o->lightPosY = 0.0f;
    o->lightPosZ = 0.0f;
    o->shadowColor = none;
    o->waveOn = 0;
    o->waveAmplitude = 0.0f;
    o->waveSpeed = 0.0f;
    o->dungeonAnimTime = 0;
    o->dungeonAnimStep = 0;
    o->waveColor = none;
    o->waveFlash = 0;
    o->waveFade = 0.0f;
    o->waveSteps = 0.0f;
    o->poisonRateX = 0.0f;
    o->poisonRateY = 0.0f;
    o->poisonRateZ = 0.0f;
    __vec_new(o->slots, 5, 8, PaletteList_Ctor);
    o->mainModels[0] = 0;
    o->mainModels[1] = 0;
    o->mainModels[2] = 0;
    o->frontModels[0] = 0;
    o->frontModels[1] = 0;
    o->frontModels[2] = 0;
    o->frontModels[3] = 0;
    o->frontModels[4] = 0;
    o->frontModels[5] = 0;
    o->frontModels[6] = 0;
    o->frontModels[7] = 0;
    o->frontModels[8] = 0;
    o->soundBanks = 0;
    o->soundBanksEnd = 0;
    o->soundBanksLimit = 0;
    o->paletteFrom = none;
    o->paletteTo = none;
    o->paletteTime = 0;
    o->paletteDuration = 0;
    o->paletteFadeActive = 0;
    o->colorFrom = none;
    o->colorTo = none;
    o->colorTime = 0;
    o->colorDuration = 0;
    o->colorFadeActive = 0;
    o->baseAmbient = 0;
    o->modelCount = 0;
    o->dungeonLevel = none;
    o->residentKind = 0;
    o->f1B0 = none;
    p138 = o->mainModels;
    p144 = o->frontModels;
    p168 = &o->soundBanks;
    o->trapEnterSub = none;
    memset(o->pakPath, 0, 0x40);
    o->entries = (BgFieldModel *)__vec_new(0, 5, 0x6C0, FieldModelSlot_Ctor);
    {
        int j;
        BgFieldModel *e;
        for (j = 0; j < 5; j++) {
            e = &o->entries[j];
            if (e)
                e->flags = 0;
            o->slots[j].entries = (void *)0;
            o->slots[j].count = 0;
        }
    }
    BgField_ResetState(o);
    BgField_ReserveParts(o);
    BgField_ClearParts(o);
    o->soundBanksEnd = o->soundBanks;
    BgSoundBankList_Reserve(p168, 10);
    BgModelList_Reserve(p138, 5);
    BgModelList_Reserve(p144, 5);
    return o;
}
