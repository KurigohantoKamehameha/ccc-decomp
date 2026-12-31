#ifndef GAME_PARTICLE_H
#define GAME_PARTICLE_H

#include "game/ref.h"
#include "game/vec.h"

enum ParticleState {
    PARTICLE_ENDLESS = 1,
    PARTICLE_DEAD = 2,
    PARTICLE_IS_MODEL = 4,
    PARTICLE_IS_TRAIL = 8,
    PARTICLE_SPAWNS_CHILDREN = 0x40
};

enum ParticleFlag {
    PARTICLE_BLEND_MASK = 3,
    PARTICLE_FROZEN = 4,
    PARTICLE_VISIBLE = 8,
    PARTICLE_NEW = 0x10,
    PARTICLE_FIXED_MATRIX = 0x20,
    PARTICLE_ATTACHED = 0x40
};

typedef struct ParticleNode {
    Mat4 matrix;
    unsigned char color[4];
    float radius;
    char pad48[0x8];
} ParticleNode;

typedef struct Particle {
    Mat4 matrix;
    Mat44A attachMatrix;
    Vec4 quaternion;
    Vec3 origin;
    Vec3 position;
    Vec3 previousPosition;
    Vec3 velocity;
    char textureAnim[8];
    short texture;
    short previousTexture;
    char uvAnim[8];
    float textureTime;
    float textureStep;
    char uvAnim2[8];
    float distortU;
    float distortV;
    char scaleAnim[0x14];
    Vec3 scale;
    char speedAnim[0xC];
    float speed;
    char rotationAnim[0x18];
    Vec3 rotation;
    char colorAnim[0x10];
    float lightRed;
    float lightGreen;
    float lightBlue;
    char pad15C[0x4];
    unsigned char red;
    unsigned char green;
    unsigned char blue;
    unsigned char alpha;
    char pad164[0xC];
    char forceAnim[0x8];
    Vec3 force;
    float forceStrength;
    float forceAngle;
    char pad18C[0x4];
    char offsetAnim[8];
    Vec3 offset;
    REF(void) model;
    int motionId;
    float time;
    float timeScale;
    float life;
    float fallSpeed;
    float spawnTimes[32];
    union {
        struct {
            signed char state;
            union {
                signed char flags;
                struct {
                    unsigned char blendMode : 3;
                    unsigned char visible : 1;
                    unsigned char isNew : 1;
                    unsigned char : 3;
                };
            };
        };
        short stateFlags;
    };
    short node;
    short next;
    short parent;
    int f244;
    char pad248[0x8];
} Particle;

typedef struct ParticlePool {
    REF(Particle) items;
    int capacity;
    int count;
    int last;
} ParticlePool;

#endif
