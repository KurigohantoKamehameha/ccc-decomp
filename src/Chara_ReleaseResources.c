#include "game/character_data.h"
#include "game/funcs.h"

typedef struct {
    int flags;
    int count;
    void **parts;
} CharacterModel;

typedef struct {
    char pad00[12];
    void *owner;
} ActorLink;

typedef struct {
    char pad00[12];
    int kind, slot, id;
    int f18;
    unsigned status, flags;
    int link;
    char pad28[0x100 - 0x28];
    char script[0x110];
    char pad210[0x3F0 - 0x210];
    char resource[0x1F0];
    int f5E0;
    char pad5E4[0x8C0 - 0x5E4];
    char controller[16];
    char motion[12];
    CharacterModel *model;
    int f8E0;
    void *attachment;
    void *textures;
    char pad8EC[0x20];
    void *effect;
    char pad910[0x38];
    unsigned *settings;
    char pad94C[0x54];
    int file;
    char first[0x20], second[0x24], third[0xB8];
    int variant;
    char padAA4[0x3C];
    char channels[4][0x420];
    char pad1B60[0x2C];
    void *data;
} ResourceActor;

extern void func_08808C24(ResourceActor *, int);
extern void func_088E3C5C(void *);
extern void func_08813044(void *);
extern void func_0880F730(void *);
extern ActorLink *func_088DB2E4(int);
extern void func_08808EE8(ResourceActor *);
extern void func_08808F14(ResourceActor *);
extern void func_08808D8C(ResourceActor *);
extern void func_0881FE18(ResourceActor *);
extern void func_08808E74(ResourceActor *);
extern void func_0881EAF8(CharacterData *, void *);
extern void func_0881E82C(int, int, unsigned char);
extern void func_08808714(void *);
extern void func_088F9A94(void *);
extern void func_0881F174(void *);
extern void func_088F8384(CharacterModel *, int, void *);
extern void func_0881EB14(CharacterData *, void *, int);
extern void func_088F8344(CharacterModel *);
extern void func_0881EB30(CharacterData *, void *);
extern void func_088DD8A4(int, int);
extern void func_0893A9B0(void *);
extern void Actor_Dtor(ResourceActor *, int);

static inline void ReleaseChannels(ResourceActor *actor)
{
    int i = 0;
    do {
        func_088E3C5C(actor->channels[i]);
    } while (++i < 4);
}

void Chara_ReleaseResources(ResourceActor *actor, unsigned char full)
{
    CharacterData *entry = CharaData_Find(actor->id);
    int i;
    func_08808C24(actor, actor->id);
    ReleaseChannels(actor);
    if (actor) {
        actor->f5E0 = 0;
        func_08813044(actor->controller);
        func_0880F730(actor->motion);
    }
    if (actor->link != -1) {
        ActorLink *link = func_088DB2E4(actor->link);
        if (link) link->owner = 0;
    }
    if (!actor->kind) func_08808EE8(actor);
    func_08808F14(actor);
    if (full) {
        func_08808D8C(actor);
        func_0881FE18(actor);
    } else {
        func_08808E74(actor);
    }
    func_0881EAF8(entry, actor->resource);
    if (full && (*actor->settings & 0x2000))
        func_0881E82C(actor->id, actor->variant, (actor->flags & 2) != 0);

    func_08808714(actor->third);
    func_08808714(actor->second);
    func_08808714(actor->first);
    if (actor->file) {
        File_Free(actor->file);
        actor->file = 0;
    }
    if ((actor->status & 0x40000) && actor->data) {
        Mem_Free(actor->data);
        actor->data = 0;
    }
    if (actor->effect) func_088F9A94(actor->effect);
    if (actor->textures) func_0881F174(actor->textures);
    func_088F8384(actor->model, 2, 0);
    for (i = 0; i < actor->model->count; ++i) {
        void *part = actor->model->parts[i];
        if (part) func_0881EB14(entry, part, i);
    }
    func_088F8344(actor->model);
    if (actor->attachment) func_0881EB30(entry, actor->attachment);
    if ((*actor->settings & 2) && full) {
        int channel = actor->slot + 10;
        if (channel < 32) func_088DD8A4(0, channel);
    }
    func_0893A9B0(actor->script);
    Actor_Dtor(actor, 3);
}
