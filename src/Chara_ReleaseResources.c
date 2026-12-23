#include "game/character_data.h"
#include "game/funcs.h"
#include "game/actor.h"
typedef struct {
    int flags;
    int count;
    void **parts;
} CharacterModel;

typedef struct {
    char pad00[12];
    void *owner;
} AssetOwner;

extern void func_08808C24(Actor *, int);
extern void PaletteAnim_Detach(void *);
extern void func_08813044(void *);
extern void func_0880F730(void *);
extern AssetOwner *AreaShape_FindById(int);
extern void func_08808EE8(Actor *);
extern void func_08808F14(Actor *);
extern void func_08808D8C(Actor *);
extern void func_0881FE18(Actor *);
extern void func_08808E74(Actor *);
extern void func_0881EAF8(CharacterData *, void *);
extern void func_0881E82C(int, int, unsigned char);
extern void func_08808714(void *);
extern void Shadow_Delete(void *);
extern void func_0881F174(void *);
extern void MotionSet_SetPak(CharacterModel *, int, void *);
extern void func_0881EB14(CharacterData *, void *, int);
extern void MotionSet_Delete(CharacterModel *);
extern void func_0881EB30(CharacterData *, void *);
extern void FieldObj_LoadScript(int, int);
extern void Script_Release(void *);
extern void Actor_Dtor(Actor *, int);

static inline void ReleaseChannels(Actor *actor)
{
    int i = 0;
    do {
        PaletteAnim_Detach(&actor->slots[i]);
    } while (++i < 4);
}

void Chara_ReleaseResources(Actor *actor, unsigned char full)
{
    CharacterData *entry = CharaData_Find(actor->id);
    int i;
    func_08808C24(actor, actor->id);
    ReleaseChannels(actor);
    if (actor) {
        actor->resource.f1F0 = 0;
        func_08813044(actor->f8C0);
        func_0880F730(actor->f8D0);
    }
    if (actor->linkId != -1) {
        AssetOwner *link = AreaShape_FindById(actor->linkId);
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
    func_0881EAF8(entry, ((char *)&actor->resource));
    if (full && (actor->settings->flags & 0x2000))
        func_0881E82C(actor->id, actor->variant, (actor->f20 & 2) != 0);

    func_08808714(((char *)&actor->f9E8));
    func_08808714(((char *)&actor->f9C4));
    func_08808714(((char *)&actor->f9A4));
    if (actor->file) {
        File_Free(actor->file);
        actor->file = 0;
    }
    if ((actor->flags & 0x40000) && actor->data) {
        Mem_Free(actor->data);
        actor->data = 0;
    }
    if (actor->effect) Shadow_Delete(actor->effect);
    if (actor->textures) func_0881F174(actor->textures);
    MotionSet_SetPak(((CharacterModel *)actor->model), 2, 0);
    for (i = 0; i < ((CharacterModel *)actor->model)->count; ++i) {
        void *part = ((CharacterModel *)actor->model)->parts[i];
        if (part) func_0881EB14(entry, part, i);
    }
    MotionSet_Delete(((CharacterModel *)actor->model));
    if (actor->attachment) func_0881EB30(entry, actor->attachment);
    if ((actor->settings->flags & 2) && full) {
        int channel = actor->f10 + 10;
        if (channel < 32) FieldObj_LoadScript(0, channel);
    }
    Script_Release(((char *)&actor->script));
    Actor_Dtor(actor, 3);
}
