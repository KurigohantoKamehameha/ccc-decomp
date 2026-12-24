struct Item;
struct S1;

struct S1 {
    char pad0[0x4];
    int positionKeys;
    int shapeKeys;
    int directionKeys;
    int rateKeys;
    int textureKeys;
    int uvKeys;
    int uvKeys2;
    int scaleKeys;
    int speedKeys;
    int colorKeys;
    int rotationKeys;
    int forceKeys;
    int offsetKeys;
    char pad38[0x8C];
    float startTime;
    float endTime;
    float time;
    float lastSpawnTime;
    short flags;
    short particleLife;
    short id;
    short parentEmitter;
    char padDC[0x1];
    unsigned char priority;
    char padDE[0xE];
    int quads;
};

extern "C" int EffectHeap_Free(int, float);
extern "C" int ParticleList_Free(void *);

extern "C" void Elem_ClearNoFail(Item *item)
{
    S1 *p0 = (S1 *)item;
    p0->positionKeys = 0;
    p0->shapeKeys = 0;
    p0->directionKeys = 0;
    p0->rateKeys = 0;
    p0->textureKeys = 0;
    p0->uvKeys = 0;
    p0->uvKeys2 = 0;
    p0->scaleKeys = 0;
    p0->speedKeys = 0;
    p0->colorKeys = 0;
    p0->rotationKeys = 0;
    p0->forceKeys = 0;
    p0->offsetKeys = 0;
    p0->flags = 0;
    p0->particleLife = 0;
    p0->startTime = 0.0f;
    p0->endTime = 0.0f;
    p0->time = 0.0f;
    p0->lastSpawnTime = 0.0f;
    p0->id = -1;
    p0->parentEmitter = -1;
    p0->priority = 0;
    if (!(p0->quads == 0)) {
        EffectHeap_Free(p0->quads, 0.0f);
        p0->quads = 0;
    }
    ParticleList_Free(((char *)p0 + 224));
}
