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

extern void Actor_FreeCostumePalettes(Actor *, int);
extern void PaletteAnim_Detach(void *);
extern void ActorCallback_Clear(void *);
extern void CharaAnimPaks_Release(void *);
extern AssetOwner *AreaShape_FindById(int);
extern void Actor_ReleaseLookAt(Actor *);
extern void Actor_ClearRotationList(Actor *);
extern void ActorMgr_Remove(Actor *);
extern void Actor_DeleteLookPose(Actor *);
extern void Actor_ReleaseLookAtNpc(Actor *);
extern void CharaData_ReleaseModel(CharacterData *, void *);
extern void Chara_FreeDungeonIcon(int, int, unsigned char);
extern void ActorTextures_Release(void *);
extern void Shadow_Delete(void *);
extern void Chara_FreeTextures(void *);
extern void MotionSet_SetPak(CharacterModel *, int, void *);
extern void CharaData_ReleaseMotionPak(CharacterData *, void *, int);
extern void MotionSet_Delete(CharacterModel *);
extern void CharaData_ReleaseUvAnimPak(CharacterData *, void *);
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
    Actor_FreeCostumePalettes(actor, actor->id);
    ReleaseChannels(actor);
    if (actor) {
        actor->resource.boneListener = 0;
        ActorCallback_Clear(actor->materialAnimCallback);
        CharaAnimPaks_Release(actor->animPaks);
    }
    if (actor->linkId != -1) {
        AssetOwner *link = AreaShape_FindById(actor->linkId);
        if (link) link->owner = 0;
    }
    if (!actor->kind) Actor_ReleaseLookAt(actor);
    Actor_ClearRotationList(actor);
    if (full) {
        ActorMgr_Remove(actor);
        Actor_DeleteLookPose(actor);
    } else {
        Actor_ReleaseLookAtNpc(actor);
    }
    CharaData_ReleaseModel(entry, ((char *)&actor->resource));
    if (full && (actor->settings->flags & 0x2000))
        Chara_FreeDungeonIcon(actor->id, actor->variant, (actor->assetFlags & 2) != 0);

    ActorTextures_Release(((char *)&actor->costumeTextures));
    ActorTextures_Release(((char *)&actor->mouthTextures));
    ActorTextures_Release(((char *)&actor->eyeTextures));
    if (actor->file) {
        File_Free(actor->file);
        actor->file = 0;
    }
    if ((actor->flags & 0x40000) && actor->data) {
        Mem_Free(actor->data);
        actor->data = 0;
    }
    if (actor->effect) Shadow_Delete(actor->effect);
    if (actor->textures) Chara_FreeTextures(actor->textures);
    MotionSet_SetPak(((CharacterModel *)actor->motionSet), 2, 0);
    for (i = 0; i < ((CharacterModel *)actor->motionSet)->count; ++i) {
        void *part = ((CharacterModel *)actor->motionSet)->parts[i];
        if (part) CharaData_ReleaseMotionPak(entry, part, i);
    }
    MotionSet_Delete(((CharacterModel *)actor->motionSet));
    if (actor->attachment) CharaData_ReleaseUvAnimPak(entry, actor->attachment);
    if ((actor->settings->flags & 2) && full) {
        int channel = actor->scriptSlot + 10;
        if (channel < 32) FieldObj_LoadScript(0, channel);
    }
    Script_Release(((char *)&actor->script));
    Actor_Dtor(actor, 3);
}
