#ifndef GAME_PARTICLE_H
#define GAME_PARTICLE_H

#include "game/vec.h"

typedef struct Particle {
    Mat4 matrix;
    Mat44A attachMatrix;
    Vec4 quaternion;
    Vec3 origin;
    Vec3 position;
    Vec3 previousPosition;
    Vec3 velocity;
    int textureAnim;
    char padC4[0x4];
    short texture;
    short previousTexture;
    char padCC[0x8];
    float textureTime;
    float textureStep;
    char padDC[0x8];
    float distortU;
    float distortV;
    char padEC[0x14];
    Vec3 scale;
    char pad10C[0xC];
    float speed;
    char pad11C[0x18];
    Vec3 rotation;
    char pad140[0x10];
    float lightRed;
    float lightGreen;
    float lightBlue;
    char pad15C[0x4];
    unsigned char red;
    unsigned char green;
    unsigned char blue;
    unsigned char alpha;
    char pad164[0x14];
    Vec3 force;
    float forceStrength;
    float forceAngle;
    char pad18C[0x4];
    char offsetAnim[8];
    Vec3 offset;
    void *model;
    int motionId;
    float time;
    float timeScale;
    float life;
    float fallSpeed;
    float spawnTimes[16];
    char pad1FC[0x40];
    signed char state;
    signed char flags;
    short node;
    short next;
    short parent;
    char pad244[0xC];
} Particle;

typedef struct ParticlePool {
    Particle *items;
    int capacity;
    int count;
    int last;
} ParticlePool;

#endif
