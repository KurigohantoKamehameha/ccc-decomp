#include "game/event_res.h"
#include "game/actor.h"
#include "game/actor_funcs.h"
#include "game/array_funcs.h"
#include "game/battle_skills.h"
#include "game/bust_tex_funcs.h"
#include "game/cam_bank_funcs.h"
#include "game/camera_globals.h"
#include "game/chara_data_funcs.h"
#include "game/chara_funcs.h"
#include "game/chara_ids.h"
#include "game/chara_pack_funcs.h"
#include "game/chara_param_funcs.h"
#include "game/effect_system_funcs.h"
#include "game/event.h"
#include "game/event_actor_funcs.h"
#include "game/event_actor_restore_funcs.h"
#include "game/event_cam_bank_funcs.h"
#include "game/event_effect_file_funcs.h"
#include "game/event_file.h"
#include "game/event_funcs.h"
#include "game/event_hidden_actor_funcs.h"
#include "game/event_model.h"
#include "game/event_model_funcs.h"
#include "game/event_model_globals.h"
#include "game/event_model_slot_funcs.h"
#include "game/event_motion_funcs.h"
#include "game/event_motion_start_funcs.h"
#include "game/event_pak_funcs.h"
#include "game/event_pak_name_funcs.h"
#include "game/event_pak_request_funcs.h"
#include "game/event_picture_funcs.h"
#include "game/event_res_funcs.h"
#include "game/event_res_globals.h"
#include "game/event_sound_bank_funcs.h"
#include "game/event_texture_funcs.h"
#include "game/field_effect_funcs.h"
#include "game/file_funcs.h"
#include "game/game_camera.h"
#include "game/if_model_funcs.h"
#include "game/layout_funcs.h"
#include "game/layout_res_funcs.h"
#include "game/libc_funcs.h"
#include "game/mem_funcs.h"
#include "game/mob.h"
#include "game/mob_funcs.h"
#include "game/model_funcs.h"
#include "game/motion.h"
#include "game/motion_pak.h"
#include "game/motion_pak_funcs.h"
#include "game/motion_set.h"
#include "game/motion_set_funcs.h"
#include "game/pak_funcs.h"
#include "game/path_funcs.h"
#include "game/res_table_funcs.h"
#include "game/save.h"
#include "game/sound_bank_funcs.h"
#include "game/sound_funcs.h"
#include "game/sound_globals.h"
#include "game/story_vars.h"
#include "game/surface_funcs.h"
#include "game/surface_globals.h"
#include "game/task.h"
#include "game/task_funcs.h"
#include "game/task_globals.h"
#include "game/tex_bank_funcs.h"
#include "game/var_funcs.h"
#include "game/vec.h"

EventModel *EventModel_Ctor(EventModel *model, int texBank, int layoutRes, int resTable, int motion)
{
    Task_Ctor((Task *)model, 0);
    model->vtable = EventModel_vtable;
    model->obj = 0;
    model->state = 0;
    model->texBank = texBank;
    model->layoutRes = layoutRes;
    model->resTable = resTable;
    model->motion = motion;
    memset(model->path, 0, sizeof(model->path));
    Task_AddChild((Task *)g_RootTask, (Task *)model);
    return model;
}

void EventModel_Dtor(EventModel *eventModel, int f)
{
    if (eventModel) {
        eventModel->vtable = EventModel_vtable;
        EventModel_ReleasePak(eventModel);
        Task_Dtor((Task *)eventModel, 0);
        if (f & 1)
            Mem_Free(eventModel);
    }
}

void EventModel_Update(EventModel *eventModel)
{
    switch (eventModel->state) {
    case 0:
        break;
    case 1:
        EventModel_RequestPak(eventModel);
        eventModel->state = 2;
        break;
    case 2:
        if (EventModel_IsPakReady(eventModel))
            eventModel->state = 0;
        break;
    case 3:
        Mob_Update(((Mob *)eventModel->obj));
        Mob_UpdateParts((MobLayout *)(int)(((Mob *)eventModel->obj)->layout), 0, 0, 0);
        break;
    case 4:
        EventModel_FreePak(eventModel);
        break;
    }
}

struct B {
    int x;
    void *p;
};

void EventModel_Draw(EventModel *eventModel)
{
    if (eventModel->state == 3)
        Mob_Draw((Script *)(((struct B *)eventModel->obj)->p), 0.0f, 0.0f, 0);
}

void EventModel_SetPath(EventModel *model, const char *path)
{
    memcpy(model->path, path, strlen(path));
    model->state = 1;
}

int EventModel_Play(EventModel *eventModel)
{
    IfModel_LoadAssets2(eventModel);
    int r1 = Mob_Play((Mob *)eventModel->obj, -1, 0, 0);
    eventModel->state = 0x3;
    return r1;
}

struct S2;

struct S2 {
    int flags;
};

int EventModel_IsDone(EventModel *eventModel)
{
    if (eventModel->state != 0x3) {
        return 0;
    }
    if ((((S2 *)eventModel->obj)->flags & 0x2) == 0) {
        return 0;
    }
    return 0x1;
}

void EventModel_Release(EventModel *eventModel)
{
    LayoutRes_Unload(eventModel->layoutRes);
    TexBank_Free(eventModel->texBank);
    ResTable_Remove(eventModel->resTable);
    if (((int)eventModel->obj) == 0) {
        return;
    }
    Mob_Delete((Mob *)eventModel->obj);
}

void EventModel_ReleasePak(EventModel *eventModel)
{
    EventModel_FreePak(eventModel);
    eventModel->done = 0x1;
}

void EventModel_RequestPak(EventModel *eventModel)
{
    char name[256];

    memset(name, 0, 255);
    Path_StripExt(eventModel->path, name);
    Pak_Request(name, 0, -1, 0, 0);
}

int EventModel_IsPakReady(EventModel *eventModel)
{
    if (!Pak_PendingCount())
        return 1;
    return 0;
}

void EventModel_FreePak(EventModel *eventModel)
{
    Pak_ReleaseByName((int)eventModel->path);
    Pak_Release((int)eventModel->path);
}

EventRes *EventRes_Ctor(EventRes *eventRes)
{
    __vec_new(eventRes->files, 0xF, 0x88, EventPakRequest_Ctor);
    __vec_new(eventRes->files2, 0xF, 0x88, EventPakRequest_Ctor);
    __vec_new(eventRes->files3, 0xF, 0x88, EventPakRequest_Ctor);
    __vec_new(eventRes->pakNames, 0xF, 0x84, EventPakName_Ctor);
    __vec_new(eventRes->paks, 0xF, 0x8, EventPak_Ctor);
    __vec_new(&eventRes->soundBanks, 0x14, 0x8, EventSoundBank_Ctor);
    __vec_new(&eventRes->textures, 0xF, 0x8, EventTexture_Ctor);
    __vec_new(&eventRes->pictures, 0xA, 0x70, EventPicture_Ctor);
    __vec_new(&eventRes->effectFiles, 0xF, 0xC, EventEffectFile_Ctor);
    __vec_new(&eventRes->models, 0xA, 0xC, EventModelSlot_Ctor);
    __vec_new(&eventRes->motions, 0xF, 0x4C, EventMotion_Ctor);
    __vec_new(&eventRes->camBanks, 0xA, 0x8, EventCamBank_Ctor);
    __vec_new(&eventRes->actors, 0xA, 0x8, EventActor_Ctor);
    __vec_new(eventRes->motionStarts, 0xF, 0x10, EventMotionStart_Ctor);
    eventRes->pakCount = 0;
    eventRes->soundBankCount = 0;
    eventRes->textureCount = 0;
    eventRes->pictureCount = 0;
    eventRes->effectFileCount = 0;
    eventRes->modelCount = 0;
    eventRes->motionCount = 0;
    eventRes->camBankCount = 0;
    eventRes->actorCount = 0;
    eventRes->motionStartCount = 0;
    eventRes->ready = 1;
    for (int i = 0; i < 0xF; i++) {
        EventRes_ClearName(eventRes, &eventRes->files[i]);
        EventRes_ClearName(eventRes, &eventRes->files2[i]);
        EventRes_ClearName(eventRes, &eventRes->files3[i]);
    }
    for (int i = 0; i < 0xF; i++) {
        memset(&eventRes->pakNames[i], 0, 0x80);
    }
    for (int i = 0; i < 0xF; i++) {
        eventRes->paks[i].handle = 0;
        eventRes->paks[i].id = -1;
    }
    return eventRes;
}

void EventRes_Dtor(EventRes *eventRes, int flags)
{
    if (!eventRes)
        return;
    __vec_delete(eventRes->pictures, 10, sizeof(EventPicture), EventPicture_Dtor, 0, 0);
    if (!(flags & 1))
        return;
    Mem_Free(eventRes);
}

void EventRes_RequestPak(EventRes *eventRes, const char *name, int value, unsigned char type, unsigned char load)
{
    char buf[256];
    int i, j;
    memset(buf, 0, 0xFF);
    memcpy(buf, name, strlen(name));
    sprintf(buf, "pack/%s", name);
    for (i = 0; i < 15; i++) {
        if (strcmp(buf, eventRes->files[i].name) == 0 || strcmp(buf, eventRes->files2[i].name) == 0)
            return;
    }
    for (j = 0; j < 15; j++) {
        if (strlen(eventRes->files[j].name) == 0) {
            EventRes_SetName(eventRes, &eventRes->files[j], buf, type, value);
            if (load)
                Pak_Request(eventRes->files[j].name, 4, -1, 0, 0);
            else
                Pak_Request(eventRes->files[j].name, 0, -1, 0, 0);
            return;
        }
    }
}

void EventRes_RequestPaks(EventRes *eventRes)
{
    int i;
    for (i = 0; i < 15; i++) {
        if (strlen(eventRes->files3[i].name)) {
            EventRes_CopyName(eventRes, &eventRes->files[i], (EventFile *)eventRes->files3[i].name);
            Pak_Request((const char *)&eventRes->files[i], 0, -1, 0, 0);
            EventRes_ClearName(eventRes, (EventFile *)eventRes->files3[i].name);
        }
    }
}

void EventRes_ReleasePaks(EventRes *eventRes)
{
    char p1[256], p2[256];
    int i, j, k, m;
    for (i = 0; i < 15; i++)
        EventRes_ClearName(eventRes, (EventFile *)eventRes->files3[i].name);
    j = 0;
    for (k = 0; k < 15; k++) {
        if (strlen(eventRes->files2[k].name) && j < 15) {
            EventRes_CopyName(eventRes, (EventFile *)eventRes->files3[j].name, (EventFile *)eventRes->files2[k].name);
            j++;
        }
        if (strlen(eventRes->files[k].name) && j < 15) {
            EventRes_CopyName(eventRes, (EventFile *)eventRes->files3[j].name, (EventFile *)eventRes->files[k].name);
            j++;
        }
        if (j >= 15)
            break;
    }
    for (m = 0; m < 15; m++) {
        if (strlen(eventRes->files2[m].name)) {
            memset(p1, 0, 0xFF);
            sprintf(p1, "%s.pak", eventRes->files2[m].name);
            Pak_ReleaseByName((int)p1);
            Pak_Release((int)p1);
            EventRes_ClearName(eventRes, (EventFile *)eventRes->files2[m].name);
        }
        if (strlen(eventRes->files[m].name)) {
            memset(p2, 0, 0xFF);
            sprintf(p2, "%s.pak", eventRes->files[m].name);
            Pak_ReleaseByName((int)p2);
            Pak_Release((int)p2);
            EventRes_ClearName(eventRes, (EventFile *)eventRes->files[m].name);
        }
    }
}

void EventRes_ReleaseAllPaks(EventRes *eventRes)
{
    char p1[256], p2[256];
    int i;
    for (i = 0; i < 15; i++) {
        if (strlen(eventRes->files2[i].name)) {
            memset(p1, 0, 0xFF);
            sprintf(p1, "%s.pak", eventRes->files2[i].name);
            Pak_ReleaseByName((int)p1);
            Pak_Release((int)p1);
            EventRes_ClearName(eventRes, (EventFile *)eventRes->files2[i].name);
        }
        if (strlen(eventRes->files[i].name)) {
            memset(p2, 0, 0xFF);
            sprintf(p2, "%s.pak", eventRes->files[i].name);
            Pak_ReleaseByName((int)p2);
            Pak_Release((int)p2);
            EventRes_ClearName(eventRes, (EventFile *)eventRes->files[i].name);
        }
    }
}

void EventRes_ReleasePakById(EventRes *eventRes, int id)
{
    char p1[256], p2[256];
    int i;
    for (i = 0; i < 15; i++) {
        if (strlen(eventRes->files2[i].name)) {
            if (eventRes->files2[i].id != id)
                continue;
            memset(p1, 0, 0xFF);
            sprintf(p1, "%s.pak", eventRes->files2[i].name);
            Pak_ReleaseByName((int)p1);
            Pak_Release((int)p1);
            EventRes_ClearName(eventRes, (EventFile *)eventRes->files2[i].name);
        }
        if (strlen(eventRes->files[i].name)) {
            if (eventRes->files[i].id != id)
                continue;
            memset(p2, 0, 0xFF);
            sprintf(p2, "%s.pak", eventRes->files[i].name);
            Pak_ReleaseByName((int)p2);
            Pak_Release((int)p2);
            EventRes_ClearName(eventRes, (EventFile *)eventRes->files[i].name);
        }
    }
}

void EventRes_ReleaseServantExPak(void *o)
{
    int v = g_Save.servantId == CHARA_ELIZABETH_PARTNER ? g_Save.chosenServantId : g_Save.servantId;
    if (v == 0x11)
        EventRes_ReleasePakById((EventRes *)o, 0x61);
    else if (v == 0x12)
        EventRes_ReleasePakById((EventRes *)o, 0x62);
    else if (v == 0x13)
        EventRes_ReleasePakById((EventRes *)o, 0x63);
    else
        EventRes_ReleasePakById((EventRes *)o, 0x64);
}

int EventRes_GetCount(EventRes *eventRes, unsigned int kind)
{
    int r = 0;
    switch (kind) {
    case 8:
        return eventRes->pakCount;
    case 0:
        return eventRes->modelCount;
    case 1:
        return eventRes->textureCount;
    case 2:
        return eventRes->pictureCount;
    case 3:
        return eventRes->motionCount;
    case 4:
        return eventRes->effectFileCount;
    case 5:
        return eventRes->soundBankCount;
    case 6:
        return eventRes->camBankCount;
    case 7:
        r = eventRes->actorCount;
        break;
    }
    return r;
}

int EventRes_GetMotionStartCount(EventRes *eventRes)
{
    return eventRes->motionStartCount;
}

EventPicture *EventRes_GetPicture(EventRes *res, int index)
{
    if (index >= 10) {
        return 0;
    }
    return &res->pictures[index];
}

EventHandle *EventRes_GetCamBank(EventRes *res, int index)
{
    if (index >= 10) {
        return 0;
    }
    return &res->camBanks[index];
}

EventModelEntry *EventRes_GetModel(EventRes *res, int index)
{
    if (index >= 10) {
        return 0;
    }
    return &res->models[index];
}

EventMotionStart *EventRes_GetMotionStart(EventRes *res, int index)
{
    if (index >= 15) {
        return 0;
    }
    return &res->motionStarts[index];
}

EventEffectFile *EventRes_GetEffectFile(EventRes *res, int index)
{
    if (index >= 15) {
        return 0;
    }
    return &res->effectFiles[index];
}

struct Link {
    int actorId, slot, motionId;
    char loop;

    Link()
    {
        actorId = -1;
        slot = -1;
        motionId = -1;
        loop = 0;
    }
};

void EventRes_ClearMotionStarts(EventRes *eventRes)
{
    for (int i = 0; i < eventRes->motionStartCount; i++)
        ((Link *)&eventRes->motionStarts)[i] = Link();
    eventRes->motionStartCount = 0;
}

void EventRes_DisableActors(EventRes *eventRes)
{
    eventRes->ready = 0;
}

void EventRes_ReplacePak(EventRes *eventRes, const char *name)
{
    int i, k, m;
    int found = 0;
    for (i = 0; i < 15; i++) {
        if (eventRes->files2[i].id == 0) {
            found = 1;
            break;
        }
    }
    if (!found) {
        EventRes_RequestPak(eventRes, name, 0, 0, 0);
        return;
    }
    for (k = 0; k < 15; k++) {
        if (eventRes->files2[k].id != -1 && EventRes_IsCharaId(eventRes, eventRes->files2[k].id)) {
            if (eventRes->files2[k].id)
                EventRes_ReleaseById(eventRes, eventRes->files2[k].id, 1);
            else
                EventRes_ReleaseById(eventRes, eventRes->files2[k].id, 1);
            EventRes_CopyName(eventRes, (EventFile *)eventRes->files3[k].name, (EventFile *)eventRes->files2[k].name);
            EventRes_ReleasePakById(eventRes, eventRes->files2[k].id);
        }
    }
    EventRes_RequestPak(eventRes, name, 0, 0, 0);
    for (m = 0; m < 15; m++) {
        if (eventRes->files3[m].id != -1) {
            if (EventRes_IsCharaId(eventRes, eventRes->files3[m].id) && eventRes->files3[m].id)
                EventRes_RequestPak(eventRes, eventRes->files3[m].name + 5, eventRes->files3[m].id, 0, 0);
            EventRes_ClearName(eventRes, (EventFile *)eventRes->files3[m].name);
        }
    }
}

void EventRes_AddPak(EventRes *eventRes, EventLoadList *list, int b)
{
    int i;
    int pakCount = eventRes->pakCount;
    if (pakCount < 15) {
        for (i = 0; i < 15; i++) {
            if (eventRes->paks[i].handle == 0) {
                eventRes->paks[i].handle = (int)list;
                eventRes->paks[i].id = b;
                eventRes->pakCount = pakCount + 1;
                break;
            }
        }
    }
}

typedef struct Spr {
    Vec2A pos;
    char pad[0x10];

    union {
        int color;

        struct {
            int c;
        } k;
    } u;

    int pad1;
    int priority;
    char pad2[8];
    unsigned int flags;
    int enabled;
    char pad3[0x14];
} Spr;

typedef struct Slot {
    int id;
    char pad[0xC];
    Spr spr;
    int x;
    char pad1[0xC];
} Slot;

void EventRes_AddPicture(EventRes *eventRes, char *path, int x)
{
    if (eventRes->pictureCount < 10) {
        int i, j = 0;
        int id;
        Spr *sprite;
        Vec2A v;
        for (i = 0; i < 10; i++) {
            if (eventRes->pictures[i].bank < 0)
                break;
            j++;
        }
        id = eventRes->pictureCount + 1000;
        eventRes->pictures[j].bank = id;
        eventRes->pictures[j].id = x;
        sprite = &(*(Spr *)&((EventRes *)eventRes)->pictures[j].surface);
        TexBank_Load(path, id, 0);
        v.x = 0.0f;
        v.y = 0.0f;
        sprite->pos = v;
        sprite->u.k.c = 0xFFFFFF;
        sprite->u.color = -1;
        sprite->priority = 0;
        sprite->enabled = 1;
        sprite->flags |= g_SurfaceHidden;
        eventRes->pictureCount++;
    }
}

void EventRes_AddTexture(EventRes *eventRes, const char *path, int id)
{
    if (eventRes->textureCount < 15) {
        int slot = 0;
        for (int i = 0; i < 15; i++) {
            if (eventRes->textures[i].handle < 0)
                break;
            slot++;
        }
        int texture = BustTex_FindIdByPath(path);
        eventRes->textures[slot].handle = texture;
        eventRes->textures[slot].id = id;
        TexBank_Load((char *)path, texture, 0);
        eventRes->textureCount++;
    }
}

struct E {
    void *data;
    int id;
    int pad8;
};

struct AddEffectFileView {
    char p[0x25A4];
    struct E e[15];
    char q[0x2CE0 - 0x25A4 - 15 * 12];
    int n;
};

void EventRes_AddEffectFile(EventRes *eventRes, char *name, int x)
{
    int i;
    if (((AddEffectFileView *)eventRes)->n < 15) {
        for (i = 0; i < 15; i++) {
            if (((AddEffectFileView *)eventRes)->e[i].data)
                continue;
            ((AddEffectFileView *)eventRes)->e[i].id = x;
            ((AddEffectFileView *)eventRes)->e[i].data = File_Load(name, 0, 0, -1, 0, 0);
            EffectSystem_AddPack((int)(((AddEffectFileView *)eventRes)->e[i].data), 1, 0);
            ((AddEffectFileView *)eventRes)->n++;
            break;
        }
    }
}

void EventRes_AddSoundBank(EventRes *eventRes, int id, int tag)
{
    int i;
    char *q;
    int b;
    if (eventRes->soundBankCount < 20) {
        i = 0;
        q = (char *)eventRes;
        do {
            i++;
            if (((EventRes *)q)->soundBanks[0].handle < 0) {
                b = SoundBank_FindByName(id);
                if (b < 0)
                    return;
                if (!Sound_LoadBank(g_Sound, b))
                    return;
                i = eventRes->soundBankCount;
                ((EventRes *)q)->soundBanks[0].handle = b;
                ((EventRes *)q)->soundBanks[0].id = tag;
                eventRes->soundBankCount = i + 1;
                break;
            }
            q += 8;
        } while (i < 20);
    }
}

void EventRes_AddCamBank(EventRes *eventRes, int path, int id)
{
    if (eventRes->camBankCount < 10) {
        for (int i = 0; i < 10; i++) {
            if (eventRes->camBanks[i].handle == 0) {
                eventRes->camBanks[i].handle = (int)CamBank_Load(path);
                if (eventRes->camBanks[i].handle) {
                    eventRes->camBanks[i].id = id;
                    eventRes->camBankCount++;
                }
                return;
            }
        }
    }
}

int EventRes_ClearName(EventRes *eventRes, EventFile *eventFile)
{
    int r0 = (int)memset(eventFile, 0, 0x80);
    eventFile->id = -1;
    eventFile->deferred = 0;
    return r0;
}

int EventRes_CopyName(EventRes *eventRes, EventFile *eventFile, EventFile *eventFile2)
{
    int r0 = (int)memcpy(eventFile, eventFile2, 0x80);
    eventFile->deferred = eventFile2->deferred;
    eventFile->id = eventFile2->id;
    return r0;
}

void EventRes_SetName(void *owner, EventFile *entry, const char *name, unsigned char type, int value)
{
    memset(entry->name, 0, sizeof(entry->name));
    sprintf(entry->name, "%s", name);
    entry->deferred = type;
    entry->id = value;
}

int EventRes_IsCharaId(EventRes *eventRes, int id)
{
    int isChara = 0;
    int chara = id;
    if (chara >= 0 && chara < 97)
        isChara = 1;
    return isChara;
}

void EventRes_AddActor(EventRes *eventRes, int kind, int variant, int ownerId)
{
    int costume;
    int slot;
    int i;
    if (eventRes->actorCount >= 10)
        return;
    switch (kind) {
    case 0x98:
        costume = Var_Get(VAR_SAKURA_COSTUME);
        break;
    case 0:
    case 1:
        costume = g_Save.playerOutfit = Var_Get(VAR_PLAYER_OUTFIT);
        break;
    case 17:
    case 18:
    case 19:
    case 20:
        costume = g_Save.servantCostume = Var_Get(VAR_SERVANT_COSTUME);
        break;
    case 2:
        costume = Var_Get(VAR_RIN_COSTUME);
        break;
    case 3:
        costume = Var_Get(VAR_RANI_COSTUME);
        break;
    case 4:
        costume = Var_Get(VAR_SHINJI_COSTUME);
        break;
    case 11:
        costume = Var_Get(VAR_LEO_COSTUME);
        break;
    default:
        costume = -1;
        break;
    }
    slot = eventRes->actorCount + 100;
    for (i = 0; i < 10; i++) {
        if (eventRes->actors[i].handle < 0) {
            eventRes->actors[i].handle = kind;
            eventRes->actors[i].id = ownerId;
            break;
        }
    }
    CharaPack_Spawn(
        1, slot, kind, 4, -1, CharaParam_FindIndex(kind), 1, 0, 1, 0, costume, variant, -1, 0, 0, 1, 0, 0, 1);
    eventRes->actorCount++;
}

void EventRes_LoadPendingMotions(EventRes *eventRes)
{
    int i;
    for (i = 0; i < 15; i++) {
        if (strlen(eventRes->pakNames[i].name)) {
            if (EventRes_AddMotion(eventRes, eventRes->pakNames[i].name, eventRes->pakNames[i].id)) {
                memset(eventRes->pakNames[i].name, 0, 0x80);
                eventRes->pakNames[i].id = -1;
            }
        }
    }
}

struct R {
    char pad[0x84];

    struct {
        int k;
        char p[0x84];
    } a[15], b[15];
};

int EventRes_HasPakId(EventRes *eventRes, int pakId)
{
    R *res = (R *)eventRes;
    for (int i = 0; i < 15; i++) {
        if (res->a[i].k == pakId)
            return 1;
        if (res->b[i].k == pakId)
            return 1;
    }
    return 0;
}

int EventRes_GetServantPakGroup(EventRes *eventRes, int x)
{
    int r = -1;
    switch (x) {
    case 25:
    case 26:
    case 27:
    case 28:
    case 29:
    case 40:
    case 41:
    case 42:
    case 43:
    case 44:
    case 55:
    case 56:
    case 57:
    case 58:
    case 59:
    case 70:
    case 71:
    case 72:
    case 73:
    case 74:
        r = 6;
        break;
    case 30:
    case 31:
    case 32:
    case 33:
    case 34:
    case 45:
    case 46:
    case 47:
    case 48:
    case 49:
    case 60:
    case 61:
    case 62:
    case 63:
    case 64:
    case 75:
    case 76:
    case 77:
    case 78:
    case 79:
        r = 7;
        break;
    case 35:
    case 36:
    case 37:
    case 38:
    case 39:
    case 50:
    case 51:
    case 52:
    case 53:
    case 54:
    case 65:
    case 66:
    case 67:
    case 68:
    case 69:
    case 80:
    case 81:
    case 82:
    case 83:
    case 84:
        r = 8;
        break;
    }
    return r;
}

int EventRes_GetServantPakIndex(void *t, int x)
{
    return (x - 25) % 5;
}

int EventRes_RefreshCharaPaks(EventRes *eventRes, int arg)
{
    char buf[128];
    int found = 0;
    int i;
    for (i = 0; i < 15; i++) {
        int servantPakGroup, v;
        if (!strlen(eventRes->files2[i].name))
            continue;
        servantPakGroup = EventRes_GetServantPakGroup(eventRes, eventRes->files2[i].id);
        if (servantPakGroup == -1)
            continue;
        EventRes_ReleaseById(eventRes, eventRes->files2[i].id, 0);
        EventRes_ReleasePakById(eventRes, eventRes->files2[i].id);
        v = EventRes_GetServantPakId(eventRes, arg, servantPakGroup);
        if (servantPakGroup < 6 || servantPakGroup >= 9)
            continue;
        if (g_Save.chosenServantId == CHARA_SABER)
            sprintf(buf, "ev_d_ner_%04d_%02d", servantPakGroup, arg);
        else if (g_Save.chosenServantId == CHARA_ARCHER)
            sprintf(buf, "ev_d_emi_%04d_%02d", servantPakGroup, arg);
        else if (g_Save.chosenServantId == CHARA_CASTER)
            sprintf(buf, "ev_d_tam_%04d_%02d", servantPakGroup, arg);
        else
            sprintf(buf, "ev_d_gil_%04d_%02d", servantPakGroup, arg);
        if (EventRes_HasPakId(eventRes, v))
            continue;
        found = 1;
        EventRes_RequestPak(eventRes, buf, v, 0, 0);
    }
    return found;
}

int EventRes_GetServantPakId(EventRes *unused, int base, int n)
{
    int r = -1;
    int k = n;
    if (k >= 6 && k < 9) {
        int chosenServantId = g_Save.chosenServantId;
        if (chosenServantId == 0x11) {
            if (n == 6)
                r = base + 25;
            else if (n == 7)
                r = base + 30;
            else if (n == 8)
                r = base + 35;
        } else if (chosenServantId == 0x12) {
            if (n == 6)
                r = base + 40;
            else if (n == 7)
                r = base + 45;
            else if (n == 8)
                r = base + 50;
        } else if (chosenServantId == 0x13) {
            if (n == 6)
                r = base + 55;
            else if (n == 7)
                r = base + 60;
            else if (n == 8)
                r = base + 65;
        } else {
            if (n == 6)
                r = base + 70;
            else if (n == 7)
                r = base + 75;
            else if (n == 8)
                r = base + 80;
        }
    }
    return r;
}

void EventRes_AddMotionStart(EventRes *res, int actorId, int slot, int motionId, unsigned char loop)
{
    int motionStartCount = res->motionStartCount;
    if (motionStartCount < 15) {
        res->motionStarts[motionStartCount].actorId = actorId;
        res->motionStarts[motionStartCount].slot = slot;
        res->motionStarts[motionStartCount].motionId = motionId;
        res->motionStarts[motionStartCount].loop = loop;
        res->motionStartCount = motionStartCount + 1;
    }
}

inline int MotionIdOf(Actor *actor)
{
    if (actor->model.motion)
        return actor->model.motion->id;
    return -1;
}

static inline void ReleaseAllActors(EventRes *eventRes)
{
    if (eventRes->actorCount > 0) {
        for (int i = 0; i < 7; i++) {
            if (eventRes->actors[i].handle >= 0) {
                Actor *actor = Actor_FindById(eventRes->actors[i].handle);
                if (actor)
                    Chara_ReleaseResources(actor, 1);
                void *d = CharaData_Find(eventRes->actors[i].handle);
                if (d)
                    CharaData_Free((CharacterData *)d);
                CharaPack_ReleaseByCharaId(eventRes->actors[i].handle);
                eventRes->actors[i].handle = -1;
            }
        }
        eventRes->actorCount = 0;
    }
}

void EventRes_ReleaseAll(EventRes *eventRes, unsigned char keepsMotion)
{
    if (eventRes->camBankCount > 0) {
        g_Camera->camAnim = 0;
        for (int i = 0; i < 10; i++) {
            if (eventRes->camBanks[i].handle) {
                CamBank_Delete((CamBank *)eventRes->camBanks[i].handle);
                eventRes->camBanks[i].handle = 0;
            }
        }
        eventRes->camBankCount = 0;
    }
    if (eventRes->soundBankCount > 0) {
        for (int i = 0; i < 20; i++) {
            if (eventRes->soundBanks[i].handle >= 0) {
                Sound_FreeBank(g_Sound, eventRes->soundBanks[i].handle);
                eventRes->soundBanks[i].handle = -1;
            }
        }
        eventRes->soundBankCount = 0;
    }
    if (eventRes->effectFileCount > 0) {
        for (int i = 0; i < 15; i++) {
            if (eventRes->effectFiles[i].data) {
                EffectSystem_RemovePack((int)eventRes->effectFiles[i].data);
                File_Free(eventRes->effectFiles[i].data);
                eventRes->effectFiles[i].data = 0;
            }
        }
        eventRes->effectFileCount = 0;
    }
    if (eventRes->motionCount > 0) {
        for (int i = 0; i < 15; i++) {
            int actorId = eventRes->motions[i].actorId;
            if (actorId >= 0) {
                Actor *actor = Actor_FindById(actorId);
                if (actor && CharaData_Find(actor->id)) {
                    int slot = eventRes->motions[i].slot;
                    if (keepsMotion) {
                        for (int j = 0; j < ((MotionPak *)actor->motionSet->paks[slot])->count; j++) {
                            if (MotionIdOf(actor) ==
                                ((Motion *)((MotionPak *)actor->motionSet->paks[slot])->motions)[j].id) {
                                EventRes_AddMotionStart(
                                    eventRes, actor->id, slot, MotionIdOf(actor), actor->model.loop != 0);
                                Model_RemoveMotion(&actor->model, actor->model.motion);
                            }
                        }
                    }
                    MotionPak_Release((MotionPak *)actor->motionSet->paks[slot]);
                    actor->motionSet->paks[slot] = 0;
                }
            }
            eventRes->motions[i].actorId = -1;
            memset(eventRes->motions[i].name, 0, 0x40);
            eventRes->motions[i].slot = -1;
            eventRes->motions[i].id = -1;
        }
        eventRes->motionCount = 0;
    }
    if (eventRes->textureCount > 0) {
        for (int i = 0; i < 15; i++) {
            if (eventRes->textures[i].handle >= 0) {
                TexBank_Free(eventRes->textures[i].handle);
                eventRes->textures[i].handle = -1;
            }
        }
        eventRes->textureCount = 0;
    }
    if (eventRes->pictureCount > 0) {
        for (int i = 0; i < 10; i++) {
            if (eventRes->pictures[i].bank >= 0) {
                TexBank_Free(eventRes->pictures[i].bank);
                eventRes->pictures[i].bank = -1;
            }
        }
        eventRes->pictureCount = 0;
    }
    if (eventRes->modelCount > 0) {
        for (int i = 0; i < 10; i++) {
            if (eventRes->models[i].model) {
                if (eventRes->models[i].model)
                    delete ((Task *)eventRes->models[i].model);
                eventRes->models[i].model = 0;
                eventRes->models[i].f0 = -1;
            }
        }
        eventRes->modelCount = 0;
    }
    ReleaseAllActors(eventRes);
    for (int i = 0; i < 15; i++) {
        if (eventRes->paks[i].handle) {
            File_Free((void *)eventRes->paks[i].handle);
            eventRes->paks[i].handle = 0;
            eventRes->paks[i].id = -1;
        }
    }
    eventRes->pakCount = 0;
    for (int i = 0; i < 15; i++) {
        memset(eventRes->pakNames[i].name, 0, 0x80);
        eventRes->pakNames[i].id = -1;
    }
}

static inline void ReleaseActorsById(EventRes *eventRes, int id)
{
    if (eventRes->actorCount > 0) {
        for (int i = 0; i < 7; i++) {
            if (eventRes->actors[i].handle >= 0 && eventRes->actors[i].id == id) {
                Actor *actor = Actor_FindById(eventRes->actors[i].handle);
                if (actor)
                    Chara_ReleaseResources(actor, 1);
                void *d = CharaData_Find(eventRes->actors[i].handle);
                if (d)
                    CharaData_Free((CharacterData *)d);
                CharaPack_ReleaseByCharaId(eventRes->actors[i].handle);
                eventRes->actors[i].handle = -1;
                eventRes->actorCount--;
            }
        }
    }
}

void EventRes_ReleaseById(EventRes *eventRes, int id, unsigned char keepsMotion)
{
    if (eventRes->camBankCount > 0) {
        g_Camera->camAnim = 0;
        for (int i = 0; i < 10; i++) {
            if (eventRes->camBanks[i].handle && eventRes->camBanks[i].id == id) {
                CamBank_Delete((CamBank *)eventRes->camBanks[i].handle);
                eventRes->camBanks[i].handle = 0;
                eventRes->camBankCount--;
            }
        }
    }
    if (eventRes->soundBankCount > 0) {
        for (int i = 0; i < 20; i++) {
            if (eventRes->soundBanks[i].handle >= 0 && eventRes->soundBanks[i].id == id) {
                Sound_FreeBank(g_Sound, eventRes->soundBanks[i].handle);
                eventRes->soundBanks[i].handle = -1;
                eventRes->soundBankCount--;
            }
        }
    }
    if (eventRes->effectFileCount > 0) {
        for (int i = 0; i < 15; i++) {
            if (eventRes->effectFiles[i].data && eventRes->effectFiles[i].id == id) {
                EffectSystem_RemovePack((int)eventRes->effectFiles[i].data);
                File_Free(eventRes->effectFiles[i].data);
                eventRes->effectFiles[i].data = 0;
                eventRes->effectFileCount--;
            }
        }
    }
    if (eventRes->motionCount > 0) {
        for (int i = 0; i < 15; i++) {
            int actorId = eventRes->motions[i].actorId;
            if (actorId >= 0 && eventRes->motions[i].id == id) {
                Actor *actor = Actor_FindById(actorId);
                if (actor && CharaData_Find(actor->id)) {
                    int slot = eventRes->motions[i].slot;
                    if (keepsMotion) {
                        for (int j = 0; j < ((MotionPak *)actor->motionSet->paks[slot])->count; j++) {
                            if (MotionIdOf(actor) ==
                                ((Motion *)((MotionPak *)actor->motionSet->paks[slot])->motions)[j].id) {
                                EventRes_AddMotionStart(
                                    eventRes, actor->id, slot, MotionIdOf(actor), actor->model.loop != 0);
                                Model_RemoveMotion(&actor->model, actor->model.motion);
                            }
                        }
                    }
                    MotionPak_Release((MotionPak *)actor->motionSet->paks[slot]);
                    actor->motionSet->paks[slot] = 0;
                }
                eventRes->motions[i].actorId = -1;
                eventRes->motions[i].slot = -1;
                eventRes->motions[i].id = -1;
                memset(eventRes->motions[i].name, 0, 0x40);
                eventRes->motionCount--;
            }
        }
    }
    if (eventRes->textureCount > 0) {
        for (int i = 0; i < 15; i++) {
            if (eventRes->textures[i].handle >= 0 && eventRes->textures[i].id == id) {
                TexBank_Free(eventRes->textures[i].handle);
                eventRes->textures[i].handle = -1;
                eventRes->textureCount--;
            }
        }
    }
    if (eventRes->pictureCount > 0) {
        for (int i = 0; i < 10; i++) {
            if (eventRes->pictures[i].bank >= 0 && eventRes->pictures[i].id == id) {
                TexBank_Free(eventRes->pictures[i].bank);
                eventRes->pictures[i].bank = -1;
                eventRes->pictureCount--;
            }
        }
    }
    if (eventRes->modelCount > 0) {
        for (int i = 0; i < 10; i++) {
            if (eventRes->models[i].model && eventRes->models[i].id == id) {
                if (eventRes->models[i].model)
                    delete ((Task *)eventRes->models[i].model);
                eventRes->models[i].model = 0;
                eventRes->models[i].f0 = -1;
                eventRes->modelCount--;
            }
        }
    }
    ReleaseActorsById(eventRes, id);
    for (int i = 0; i < 15; i++) {
        if (eventRes->paks[i].handle && eventRes->paks[i].id == id) {
            File_Free((void *)eventRes->paks[i].handle);
            eventRes->paks[i].handle = 0;
            eventRes->paks[i].id = -1;
            eventRes->pakCount--;
        }
    }
    for (int i = 0; i < 15; i++) {
        if (eventRes->pakNames[i].id == id) {
            memset(eventRes->pakNames[i].name, 0, 0x80);
            eventRes->pakNames[i].id = -1;
        }
    }
}

void EventRes_ReleaseActors(EventRes *res)
{
    int i;
    for (i = 0; i < 10; i++) {
        int id = res->actors[i].handle;
        if (id >= 0)
            FieldEffect_DeleteByTarget((int)Actor_FindById(id));
    }
}

void EventRes_AttachMotions(EventRes *eventRes, Actor *actor)
{
    int i;
    for (i = 0; i < 15; i++) {
        if (eventRes->motions[i].actorId == actor->id) {
            int v;
            CharaData_GetMotionPak(CharaData_Find(eventRes->motions[i].actorId), eventRes->motions[i].slot, &v,
                (int)eventRes->motions[i].name, 0, 0);
            MotionSet_SetPak(actor->motionSet, eventRes->motions[i].slot, v);
        }
    }
}

EventMotionStart *EventMotionStart_Ctor(EventMotionStart *eventMotionStart)
{
    eventMotionStart->actorId = -1;
    eventMotionStart->slot = -1;
    eventMotionStart->motionId = -1;
    eventMotionStart->loop = 0;
    return eventMotionStart;
}

void *EventActor_Ctor(EventHandle *actor)
{
    actor->handle = -1;
    actor->id = -1;
    return actor;
}

EventHandle *EventCamBank_Ctor(EventHandle *eventHandle)
{
    eventHandle->handle = 0;
    eventHandle->id = -1;
    return eventHandle;
}

EventMotion *EventMotion_Ctor(EventMotion *eventMotion)
{
    eventMotion->slot = -1;
    eventMotion->actorId = -1;
    eventMotion->id = -1;
    return eventMotion;
}

int *EventModelSlot_Ctor(int *slot)
{
    slot[0] = -1;
    slot[1] = 0;
    slot[2] = -1;
    return slot;
}

EventEffectFile *EventEffectFile_Ctor(EventEffectFile *eventEffectFile)
{
    eventEffectFile->pak = -1;
    eventEffectFile->data = 0;
    eventEffectFile->id = -1;
    return eventEffectFile;
}

void *EventPicture_Ctor(EventPicture *picture)
{
    picture->bank = -1;
    Surface_Ctor(&picture->surface);
    picture->id = -1;
    picture->negatePriority = 0;
    return picture;
}

void EventPicture_Dtor(EventPicture *picture, int flag)
{
    if (picture) {
        Surface_Dtor(&picture->surface, 2);
        if (flag & 1)
            Mem_Free(picture);
    }
}

void *EventTexture_Ctor(EventHandle *texture)
{
    texture->handle = -1;
    texture->id = -1;
    return texture;
}

EventHandle *EventSoundBank_Ctor(EventHandle *eventHandle)
{
    eventHandle->handle = -1;
    eventHandle->id = -1;
    return eventHandle;
}

EventHandle *EventPak_Ctor(EventHandle *eventHandle)
{
    eventHandle->handle = 0;
    eventHandle->id = -1;
    return eventHandle;
}

void *EventPakName_Ctor(EventPakName *name)
{
    name->id = -1;
    return name;
}

EventFile *EventPakRequest_Ctor(EventFile *eventFile)
{
    eventFile->deferred = 0;
    eventFile->id = -1;
    return eventFile;
}

int *EventHiddenActor_Ctor(int *actorId)
{
    *actorId = -1;
    return actorId;
}

struct S1;

struct S1 {
    int actorId;
    int level;
    int who;
};

void *EventActorRestore_Ctor(void *restoreArg)
{
    S1 *restore = (S1 *)restoreArg;
    restore->actorId = -1;
    restore->level = 0;
    restore->who = -1;
    return restore;
}
