#include "game/bg_field.h"
#include "game/bg_field_model.h"
#include "game/bg_field_funcs.h"
#include "game/bg_model_list_funcs.h"
#include "game/bg_sound_bank_list_funcs.h"
#include "game/field_model_slot_funcs.h"
#include "game/libc_funcs.h"
#include "game/palette_list_funcs.h"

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
void BgField_ClearParts(void *);
}

void *BgField_Ctor(BgField *bgField)
{
    const int none = -1;
    int *p138, *p144, *p168;
    ((Obj *)bgField)->id = none;
    ((Obj *)bgField)->flags = 0;
    ((Obj *)bgField)->entries = 0;
    ((Obj *)bgField)->map = 0;
    ((Obj *)bgField)->partCollisions = 0;
    ((Obj *)bgField)->collision = 0;
    ((Obj *)bgField)->shadowCollision = 0;
    ((Obj *)bgField)->shadowSeen = 0;
    ((Obj *)bgField)->design = 0;
    ((Obj *)bgField)->navigation = 0;
    ((Obj *)bgField)->fogEnabled = 0;
    ((Obj *)bgField)->fogColor = 0xFFFFFFFF;
    ((Obj *)bgField)->fogNear = 0.0f;
    ((Obj *)bgField)->fogFar = 0.0f;
    ((Obj *)bgField)->f98 = 0;
    ((Obj *)bgField)->lightBox = 0;
    ((Obj *)bgField)->lightOn = 0;
    ((Obj *)bgField)->lightDirX = 0.0f;
    ((Obj *)bgField)->lightDirY = 0.0f;
    ((Obj *)bgField)->lightDirZ = 0.0f;
    ((Obj *)bgField)->lightPosX = 0.0f;
    ((Obj *)bgField)->lightPosY = 0.0f;
    ((Obj *)bgField)->lightPosZ = 0.0f;
    ((Obj *)bgField)->shadowColor = none;
    ((Obj *)bgField)->waveOn = 0;
    ((Obj *)bgField)->waveAmplitude = 0.0f;
    ((Obj *)bgField)->waveSpeed = 0.0f;
    ((Obj *)bgField)->dungeonAnimTime = 0;
    ((Obj *)bgField)->dungeonAnimStep = 0;
    ((Obj *)bgField)->waveColor = none;
    ((Obj *)bgField)->waveFlash = 0;
    ((Obj *)bgField)->waveFade = 0.0f;
    ((Obj *)bgField)->waveSteps = 0.0f;
    ((Obj *)bgField)->poisonRateX = 0.0f;
    ((Obj *)bgField)->poisonRateY = 0.0f;
    ((Obj *)bgField)->poisonRateZ = 0.0f;
    __vec_new(((Obj *)bgField)->slots, 5, 8, (void (*)(void *))PaletteList_Ctor);
    ((Obj *)bgField)->mainModels[0] = 0;
    ((Obj *)bgField)->mainModels[1] = 0;
    ((Obj *)bgField)->mainModels[2] = 0;
    ((Obj *)bgField)->frontModels[0] = 0;
    ((Obj *)bgField)->frontModels[1] = 0;
    ((Obj *)bgField)->frontModels[2] = 0;
    ((Obj *)bgField)->frontModels[3] = 0;
    ((Obj *)bgField)->frontModels[4] = 0;
    ((Obj *)bgField)->frontModels[5] = 0;
    ((Obj *)bgField)->frontModels[6] = 0;
    ((Obj *)bgField)->frontModels[7] = 0;
    ((Obj *)bgField)->frontModels[8] = 0;
    ((Obj *)bgField)->soundBanks = 0;
    ((Obj *)bgField)->soundBanksEnd = 0;
    ((Obj *)bgField)->soundBanksLimit = 0;
    ((Obj *)bgField)->paletteFrom = none;
    ((Obj *)bgField)->paletteTo = none;
    ((Obj *)bgField)->paletteTime = 0;
    ((Obj *)bgField)->paletteDuration = 0;
    ((Obj *)bgField)->paletteFadeActive = 0;
    ((Obj *)bgField)->colorFrom = none;
    ((Obj *)bgField)->colorTo = none;
    ((Obj *)bgField)->colorTime = 0;
    ((Obj *)bgField)->colorDuration = 0;
    ((Obj *)bgField)->colorFadeActive = 0;
    ((Obj *)bgField)->baseAmbient = 0;
    ((Obj *)bgField)->modelCount = 0;
    ((Obj *)bgField)->dungeonLevel = none;
    ((Obj *)bgField)->residentKind = 0;
    ((Obj *)bgField)->f1B0 = none;
    p138 = ((Obj *)bgField)->mainModels;
    p144 = ((Obj *)bgField)->frontModels;
    p168 = &((Obj *)bgField)->soundBanks;
    ((Obj *)bgField)->trapEnterSub = none;
    memset(((Obj *)bgField)->pakPath, 0, 0x40);
    ((Obj *)bgField)->entries = (BgFieldModel *)__vec_new(0, 5, 0x6C0, (void (*)(void *))FieldModelSlot_Ctor);
    {
        int j;
        BgFieldModel *e;
        for (j = 0; j < 5; j++) {
            e = &((Obj *)bgField)->entries[j];
            if (e)
                e->flags = 0;
            ((Obj *)bgField)->slots[j].entries = (void *)0;
            ((Obj *)bgField)->slots[j].count = 0;
        }
    }
    BgField_ResetState((Obj *)bgField);
    BgField_ReserveParts((int)((Obj *)bgField));
    BgField_ClearParts((Obj *)bgField);
    ((Obj *)bgField)->soundBanksEnd = ((Obj *)bgField)->soundBanks;
    BgSoundBankList_Reserve(p168, 10);
    BgModelList_Reserve(p138, 5);
    BgModelList_Reserve(p144, 5);
    return ((Obj *)bgField);
}
