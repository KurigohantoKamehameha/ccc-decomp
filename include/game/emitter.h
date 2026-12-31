#ifndef GAME_EMITTER_H
#define GAME_EMITTER_H

#include "game/ref.h"
#include "game/vec.h"

#include "game/key_anim.h"

#include "game/particle_list.h"

// FOLLOWED: a child emitter needs the matrices of the particles, also of invisible ones.
enum EmitterFlag {
    EMITTER_FIRST_UPDATE = 1,
    EMITTER_ENDLESS = 2,
    EMITTER_FINISHED = 4,
    EMITTER_FOLLOWED = 8,
    EMITTER_ON_SCREEN = 0x10,
    EMITTER_FADES_IN = 0x40,
    EMITTER_FADES_OUT = 0x80
};

enum EmitterFlag2 {
    EMITTER_LIT = 1,
    EMITTER_FOLLOWS_POSITION = 2,
    EMITTER_FOLLOWS_ROTATION = 4,
    EMITTER_FOLLOW_MASK = 6,
    EMITTER_BLEND_MASK = 0x18,
    EMITTER_HAS_SPAWNED = 0x20
};

enum EmitterFollowMode {
    FOLLOW_NOTHING,
    FOLLOW_POSITION,
    FOLLOW_ROTATION
};

enum EmitterKind {
    EMITTER_QUADS,
    EMITTER_POINTS,
    EMITTER_MODELS,
    EMITTER_LIGHTS,
    EMITTER_BURST,
    EMITTER_TRAILS,
    EMITTER_DISTORTION,
    EMITTER_FLARES,
    EMITTER_BLUR,
    EMITTER_ZOOM
};

// Bone ids start at ATTACH_BONE_FIRST. The kinds from SCREEN_CENTER up to CAMERA_XZ are on the screen.
enum EffectAttachKind {
    ATTACH_WORLD,
    ATTACH_PARENT_PARTICLE = 6,
    ATTACH_SCREEN_CENTER = 11,
    ATTACH_PROJECTED = 12,
    ATTACH_CAMERA_XZ = 16,
    ATTACH_CAMERA = 17,
    ATTACH_CAMERA_ON_TOP = 18,
    ATTACH_MODEL = 21,
    ATTACH_MODEL_XZ = 22,
    ATTACH_BONE_FIRST = 26,
    ATTACH_BONE_END = 0x402
};

enum EmitterShape {
    EMITTER_SHAPE_BALL,
    EMITTER_SHAPE_SPHERE,
    EMITTER_SHAPE_BOX,
    EMITTER_SHAPE_CIRCLE,
    EMITTER_SHAPE_ELLIPSOID
};

enum EmitterDirection {
    EMITTER_DIRECTION_FIXED,
    EMITTER_DIRECTION_INWARD,
    EMITTER_DIRECTION_OUTWARD
};

// UPRIGHT only turns around the Y axis. In the OFFSET modes the offset turns with the camera too.
enum ParticleRotation {
    ROTATION_FACE_CAMERA,
    ROTATION_FACE_CAMERA_OFFSET,
    ROTATION_UPRIGHT,
    ROTATION_UPRIGHT_OFFSET,
    ROTATION_FREE,
    ROTATION_FREE_FLAT,
    ROTATION_FREE_SIDEWAYS,
    ROTATION_ALONG_MOTION
};

enum ParticleForce {
    PARTICLE_FORCE_WORLD,
    PARTICLE_FORCE_LOCAL,
    PARTICLE_FORCE_ROTATED
};

enum RotationOrder {
    ROTATION_ORDER_XYZ,
    ROTATION_ORDER_XZY,
    ROTATION_ORDER_YXZ,
    ROTATION_ORDER_YZX,
    ROTATION_ORDER_ZXY,
    ROTATION_ORDER_ZYX
};

enum EffectBlend {
    EFFECT_BLEND_ALPHA,
    EFFECT_BLEND_ADD,
    EFFECT_BLEND_SUBTRACT,
    EFFECT_BLEND_BY_COLOR
};

typedef struct Emitter {
    REF(Vec4) depthFade;
    int positionKeys;
    int shapeKeys;
    int directionKeys;
    int rateKeys;
    REF(void) textureKeys;
    REF(void) uvKeys;
    REF(void) uvKeys2;
    REF(void) scaleKeys;
    REF(void) speedKeys;
    REF(void) colorKeys;
    REF(void) rotationKeys;
    REF(void) forceKeys;
    REF(void) offsetKeys;
    Vec3 lastPosition;
    PosKeyAnim position;
    ShapeKeyAnim shape;
    DirKeyAnim direction;
    RateKeyAnim rate;
    float gravity;
    int kind;
    int rotationOrder;
    float fadeInStart;
    float fadeInRate;
    float fadeOutEnd;
    float fadeOutRate;
    float fC0;
    float startTime;
    float endTime;
    float time;
    float lastSpawnTime;
    union {
        struct {
            union {
                signed char flags;
                struct {
                    unsigned char firstUpdate : 1;
                    unsigned char endless : 1;
                    unsigned char flag2 : 1;
                    unsigned char flag3 : 1;
                    unsigned char onScreen : 1;
                    unsigned char flag5 : 1;
                    unsigned char fadesIn : 1;
                    unsigned char fadesOut : 1;
                };
            };
            union {
                signed char flags2;
                struct {
                    unsigned char lit : 1;
                    unsigned char followMode : 2;
                    unsigned char blendMode : 2;
                    unsigned char : 3;
                };
            };
        };
        short flags16;
    };
    unsigned short particleLife;
    short id;
    short parentEmitter;
    unsigned char index;
    signed char priority;
    unsigned char timeScaleRandom;
    char padDF[0x1];
    ParticleList particles;
    REF(void) quads;
    unsigned short quadCount;
    char padF2[0x2];
    int textureWrap;
    int textureWrap2;
} Emitter;

typedef struct EmitterPool {
    REF(Emitter) items;
    int capacity;
    int count;
    int last;
} EmitterPool;

#endif
