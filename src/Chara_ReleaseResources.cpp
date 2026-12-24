#include "game/character_data.h"
#include "game/actor_funcs.h"
#include "game/motion_set.h"
#include "game/actor_callback_funcs.h"
#include "game/actor_textures_funcs.h"
#include "game/area_shape_funcs.h"
#include "game/chara_anim_paks_funcs.h"
#include "game/chara_data_funcs.h"
#include "game/chara_funcs.h"
#include "game/field_obj_funcs.h"
#include "game/file_funcs.h"
#include "game/mem_funcs.h"
#include "game/motion_set_funcs.h"
#include "game/palette_anim_funcs.h"
#include "game/script_funcs.h"
#include "game/shadow_funcs.h"

extern "C" {
typedef struct AreaShapeOwner
{
    char pad00[12];
    void *owner;
} AreaShapeOwner;

static inline void DetachPaletteAnims(Actor *actor)
{
    int i = 0;
    do {
        PaletteAnim_Detach(&actor->paletteAnims[i]);
    } while (++i < 4);
}

void Chara_ReleaseResources(Actor *actor, unsigned char full)
{
    CharacterData *entry = CharaData_Find(actor->id);
    int i;
    Actor_FreeCostumePalettes(actor, actor->id);
    DetachPaletteAnims(actor);
    if (actor) {
        actor->model.boneListener = 0;
        ActorCallback_Clear(&actor->materialAnimCallback);
        CharaAnimPaks_Release(&actor->animPaks);
    }
    if (actor->linkId != -1) {
        AreaShapeOwner *shape = (AreaShapeOwner *)AreaShape_FindById(actor->linkId);
        if (shape)
            shape->owner = 0;
    }
    if (!actor->kind)
        Actor_ReleaseLookAt(actor);
    Actor_ClearRotationList(actor);
    if (full) {
        ActorMgr_Remove(actor);
        Actor_DeleteLookPose(actor);
    } else {
        Actor_ReleaseLookAtNpc(actor);
    }
    CharaData_ReleaseModel(entry, (int)&actor->model);
    if (full && (actor->settings->flags & 0x2000))
        Chara_FreeDungeonIcon(actor->id, actor->variant, (actor->assetFlags & 2) != 0);

    ActorTextures_Release(&actor->costumeTextures);
    ActorTextures_Release(&actor->mouthTextures);
    ActorTextures_Release(&actor->eyeTextures);
    if (actor->file) {
        File_Free((void *)actor->file);
        actor->file = 0;
    }
    if ((actor->flags & ACTOR_OWNS_DATA) && actor->data) {
        Mem_Free(actor->data);
        actor->data = 0;
    }
    if (actor->effect)
        Shadow_Delete((Shadow *)actor->effect);
    if (actor->textures)
        Chara_FreeTextures((CharaTextures *)actor->textures);
    MotionSet_SetPak(actor->motionSet, 2, 0);
    for (i = 0; i < ((MotionSet *)actor->motionSet)->count; ++i) {
        void *pak = ((MotionSet *)actor->motionSet)->paks[i];
        if (pak)
            CharaData_ReleaseMotionPak(entry, (int)pak, i);
    }
    MotionSet_Delete(actor->motionSet);
    if (actor->attachment)
        CharaData_ReleaseUvAnimPak(entry, (int)actor->attachment);
    if ((actor->settings->flags & 2) && full) {
        int slot = actor->scriptSlot + 10;
        if (slot < 32)
            FieldObj_LoadScript(0, slot);
    }
    Script_Release(&actor->script);
    Actor_Dtor(actor, 3);
}
}
