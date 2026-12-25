#include "game/vec.h"
#include "game/effect.h"
#include "game/effect_context_funcs.h"
#include "game/emitter_entry.h"
#include "game/emitter_shape_anim_funcs.h"
#include "game/emitter_rate_anim_funcs.h"
#include "game/shape_keys_funcs.h"
#include "game/uv_keys_funcs.h"
#include "game/emitter_pos_anim_funcs.h"
#include "game/emitter_dir_anim_funcs.h"
#include "game/texture_keys_funcs.h"

extern "C" {
typedef struct Em {
    unsigned short particleLife, timeScaleRandom;
    float gravity;
    unsigned short kind, positionOffset, shapeOffset, directionOffset, rateOffset, textureOffset, scaleOffset,
        speedOffset, colorOffset, rotationOffset, forceOffset, offsetOffset;
} Em;

typedef struct Emitter {
    Vec4 *depthFade;
    char *positionKeys, *shapeKeys, *directionKeys, *rateKeys, *textureKeys, *uvKeys, *uvKeys2, *scaleKeys, *speedKeys,
        *colorKeys, *rotationKeys, *forceKeys, *offsetKeys;
    char p38[0xC];
    char positionAnim[0x14];
    char shapeAnim[0x20];
    char directionAnim[0x1C];
    char rateAnim[0x10];
    float gravity;
    int kind;
    int rotationOrder;
    float fadeInStart, fadeInRate, fadeOutEnd, fadeOutRate, fC0, startTime, endTime, time, lastSpawnTime;
    unsigned char firstUpdate : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1;
    unsigned char c0 : 1, c1 : 2, c3 : 2, c5 : 3;
    short particleLife;
    short id;
    short parentEmitter;
    unsigned char index;
    signed char priority;
    char timeScaleRandom;
    char pdf[0xF4 - 0xDF];
    int textureWrap, textureWrap2;
} Emitter;

unsigned PositionKeys_GetAttachKind(char *);
float sqrtf(float);

static __inline char *Off(char *b, int o)
{
    char *r = 0;
    if (o)
        r = b + o;
    return r;
}

#define S(k, f)                                                                                                        \
    p = e->f ? base + e->f : 0;                                                                                        \
    o->k = p;

static __inline unsigned char Chk3(Emitter *emitter)
{
    return PositionKeys_GetAttachKind(emitter->positionKeys) >= 0xB &&
           PositionKeys_GetAttachKind(emitter->positionKeys) < 0x10;
}

int Emitter_Setup(Emitter *o, char *base, EmitterEntry *entry, short parentEmitter, unsigned char index, int flag)
{
    Em *e;
    char *p;
    int ret = 1;
    if (entry->dataOffset) {
        e = (Em *)(base + entry->dataOffset);
        if (e->kind != 3 || ((Effect *)EffectContext_GetEffect())->lights) {
            o->startTime = entry->startTime;
            o->endTime = entry->endTime;
            o->lastSpawnTime = 0.0f;
            o->parentEmitter = parentEmitter;
            ret = 1;
            o->priority = entry->priority;
            if (entry->fC > 0)
                o->fC0 = sqrtf(entry->fC * 0.01f);
            else
                o->fC0 = entry->fC;
            o->index = index;
            o->particleLife = e->particleLife;
            o->timeScaleRandom = e->timeScaleRandom;
            o->gravity = e->gravity * 0.01f;
            o->kind = e->kind;
            S(positionKeys, positionOffset)
            S(shapeKeys, shapeOffset)
            S(directionKeys, directionOffset)
            S(rateKeys, rateOffset)
            S(textureKeys, textureOffset)
            S(scaleKeys, scaleOffset)
            S(speedKeys, speedOffset)
            S(colorKeys, colorOffset)
            S(forceKeys, forceOffset)
            if (o->kind != 1) {
                o->rotationKeys = Off(base, e->rotationOffset);
                o->offsetKeys = Off(base, e->offsetOffset);
                if (o->textureKeys) {
                    p = 0;
                    if (TextureKeys_GetUvOffset(o->textureKeys))
                        p = base + TextureKeys_GetUvOffset(o->textureKeys);
                    o->uvKeys = p;
                    p = 0;
                    if (TextureKeys_GetUvOffset2(o->textureKeys))
                        p = base + TextureKeys_GetUvOffset2(o->textureKeys);
                    o->uvKeys2 = p;
                    o->textureWrap = o->uvKeys ? UvKeys_GetWrap(o->uvKeys) : 1;
                    o->textureWrap2 = o->uvKeys2 ? UvKeys_GetWrap(o->uvKeys2) : 1;
                } else {
                    o->textureWrap = ret;
                    o->textureWrap2 = ret;
                }
            }
            o->rotationOrder = ShapeKeys_GetRotationOrder(o->shapeKeys);
            EmitterPosAnim_Init((PosKeyAnim *)o->positionAnim, (int)o->positionKeys);
            EmitterShapeAnim_Init((ShapeKeyAnim *)o->shapeAnim, (int)o->shapeKeys);
            EmitterDirAnim_Init((DirKeyAnim *)o->directionAnim, (int)o->directionKeys);
            EmitterRateAnim_Init((RateKeyAnim *)o->rateAnim, (int)o->rateKeys);
            o->depthFade = (Vec4 *)(entry->depthFadeOffset ? base + entry->depthFadeOffset : 0);
            if (o->depthFade && o->kind != 6) {
                o->fadeInStart = o->depthFade->x;
                o->fadeInRate = o->depthFade->y;
                o->fadeOutEnd = o->depthFade->z;
                o->fadeOutRate = o->depthFade->w;
            } else {
                o->fadeInRate = -1.0f;
                o->fadeOutRate = -1.0f;
            }
            *(short *)((char *)o + 0xD4) = 0;
            o->firstUpdate = 1;
            o->b1 = (unsigned char)(entry->endTime == 0);
            o->b4 = Chk3(o);
            o->b5 = (unsigned char)entry->f9;
            o->b6 = (unsigned char)(o->fadeInRate <= 0.0f ? 0 : 1);
            o->b7 = (unsigned char)(o->fadeOutRate <= 0.0f ? 0 : 1);
            o->c0 = flag;
            o->c1 = (unsigned char)entry->hidesParent;
            o->c3 = (unsigned char)entry->fD;
            if (o->b4)
                o->gravity = -o->gravity;
            return ret;
        }
    }
    return 0;
}
}
