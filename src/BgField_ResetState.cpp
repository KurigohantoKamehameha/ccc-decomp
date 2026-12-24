#include "game/vec_copy.h"
#include "game/bg_field_funcs.h"
#include "game/collision_group_funcs.h"

extern "C" {
struct Obj {
    char pad[0x20];
    char sub[0x68];
    int fogEnabled;
    int fogColor;
    float fogNear;
    float fogFar;
    char pad2[0xC];
    int lightOn;
    char pad3[8];
    Pos3W lightDirection;
    Pos3W lightPosition;
    int shadowColor;
    char pad4[0xC];
    int waveOn;
    float waveAmplitude;
    float waveSpeed;
    int pad5;
    int dungeonAnimStep;
    int waveColor;
};

void BgField_ResetState(void *oArg)
{
    Obj *o = (Obj *)oArg;
    o->lightOn = 1;
    o->lightDirection = Pos3W(0.0f, 0.93969297f, 0.34202f);
    o->lightPosition = Pos3W(0.0f, 0.0f, 0.0f);
    o->shadowColor = 0x80FFFFFF;
    o->fogEnabled = 0;
    o->fogNear = 0.0f;
    o->fogFar = 1000.0f;
    o->fogColor = 0;
    o->waveOn = 0;
    o->waveAmplitude = 0.0f;
    o->dungeonAnimStep = 0;
    o->waveSpeed = 0.0f;
    o->waveColor = 0;
    CollisionGroup_Init((CollisionGroup *)o->sub);
}
}
