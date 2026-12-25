#include "game/event_res.h"
#include "game/actor_funcs.h"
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
#include "game/event_cam_bank_funcs.h"
#include "game/event_effect_file_funcs.h"
#include "game/event_file.h"
#include "game/event_funcs.h"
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
#include "game/file_funcs.h"
#include "game/game_camera.h"
#include "game/libc_funcs.h"
#include "game/mem_funcs.h"
#include "game/model_funcs.h"
#include "game/motion.h"
#include "game/motion_pak.h"
#include "game/motion_pak_funcs.h"
#include "game/motion_set.h"
#include "game/pak_funcs.h"
#include "game/save.h"
#include "game/sound_bank_funcs.h"
#include "game/sound_funcs.h"
#include "game/sound_globals.h"
#include "game/story_vars.h"
#include "game/surface_globals.h"
#include "game/task.h"
#include "game/tex_bank_funcs.h"
#include "game/var_funcs.h"
#include "game/vec.h"

extern "C" {
extern void *__vec_new(void *, int, int, void *);
extern int __vec_delete(int, int, int, void *, int, int);
extern char D_089BD6F8[1];
}

EventRes *EventRes_Ctor(EventRes *eventRes)
{
    __vec_new(eventRes->files, 0xF, 0x88, (void *)EventPakRequest_Ctor);
    __vec_new(eventRes->files2, 0xF, 0x88, (void *)EventPakRequest_Ctor);
    __vec_new(eventRes->files3, 0xF, 0x88, (void *)EventPakRequest_Ctor);
    __vec_new(eventRes->pakNames, 0xF, 0x84, (void *)EventPakName_Ctor);
    __vec_new(eventRes->paks, 0xF, 0x8, (void *)EventPak_Ctor);
    __vec_new(((char *)&eventRes->soundBanks), 0x14, 0x8, (void *)EventSoundBank_Ctor);
    __vec_new(((char *)&eventRes->textures), 0xF, 0x8, (void *)EventTexture_Ctor);
    __vec_new(((char *)&eventRes->pictures), 0xA, 0x70, (void *)EventPicture_Ctor);
    __vec_new(((char *)&eventRes->effectFiles), 0xF, 0xC, (void *)EventEffectFile_Ctor);
    __vec_new(((char *)&eventRes->models), 0xA, 0xC, (void *)EventModelSlot_Ctor);
    __vec_new(((char *)&eventRes->motions), 0xF, 0x4C, (void *)EventMotion_Ctor);
    __vec_new(((char *)&eventRes->camBanks), 0xA, 0x8, (void *)EventCamBank_Ctor);
    __vec_new(((char *)&eventRes->actors), 0xA, 0x8, (void *)EventActor_Ctor);
    __vec_new(eventRes->motionStarts, 0xF, 0x10, (void *)EventMotionStart_Ctor);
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

void EventRes_Dtor(int p0, int p1)
{
    if (p0 == 0) {
        return;
    }
    __vec_delete((p0 + 8512), 0xA, 0x70, (&EventPicture_Dtor), 0, 0);
    if ((p1 & 0x1) == 0) {
        return;
    }
    Mem_Free((void *)(p0));
    return;
}

void EventRes_RequestPak(EventRes *eventRes, const char *name, int value, unsigned char type, unsigned char load)
{
    char buf[256];
    int i, j;
    memset(buf, 0, 0xFF);
    memcpy(buf, name, strlen(name));
    sprintf(buf, D_089BD6F8, name);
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
            sprintf(p1, D_089BD700, eventRes->files2[m].name);
            Pak_ReleaseByName((int)p1);
            Pak_Release((int)p1);
            EventRes_ClearName(eventRes, (EventFile *)eventRes->files2[m].name);
        }
        if (strlen(eventRes->files[m].name)) {
            memset(p2, 0, 0xFF);
            sprintf(p2, D_089BD700, eventRes->files[m].name);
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
            sprintf(p1, D_089BD700, eventRes->files2[i].name);
            Pak_ReleaseByName((int)p1);
            Pak_Release((int)p1);
            EventRes_ClearName(eventRes, (EventFile *)eventRes->files2[i].name);
        }
        if (strlen(eventRes->files[i].name)) {
            memset(p2, 0, 0xFF);
            sprintf(p2, D_089BD700, eventRes->files[i].name);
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
            sprintf(p1, D_089BD700, eventRes->files2[i].name);
            Pak_ReleaseByName((int)p1);
            Pak_Release((int)p1);
            EventRes_ClearName(eventRes, (EventFile *)eventRes->files2[i].name);
        }
        if (strlen(eventRes->files[i].name)) {
            if (eventRes->files[i].id != id)
                continue;
            memset(p2, 0, 0xFF);
            sprintf(p2, D_089BD700, eventRes->files[i].name);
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

void EventRes_AddPak(EventRes *eventRes, EventLoadList *eventLoadList, int b)
{
    int i;
    int n = eventRes->pakCount;
    if (n < 15) {
        for (i = 0; i < 15; i++) {
            if (eventRes->paks[i].handle == 0) {
                eventRes->paks[i].handle = (int)eventLoadList;
                eventRes->paks[i].id = b;
                eventRes->pakCount = n + 1;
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

typedef struct O {
    char pad[0x2140];
    Slot slots[10];
    char pad2[0x2CDC - 0x2140 - 10 * 0x70];
    int count;
} O;

void EventRes_AddPicture(EventRes *eventRes, char *path, int x)
{
    if (((O *)eventRes)->count < 10) {
        int i, j = 0;
        int id;
        Spr *s;
        Vec2A v;
        for (i = 0; i < 10; i++) {
            if (((O *)eventRes)->slots[i].id < 0)
                break;
            j++;
        }
        id = ((O *)eventRes)->count + 1000;
        ((O *)eventRes)->slots[j].id = id;
        ((O *)eventRes)->slots[j].x = x;
        s = &((O *)eventRes)->slots[j].spr;
        TexBank_Load(path, id, 0);
        v.x = 0.0f;
        v.y = 0.0f;
        s->pos = v;
        s->u.k.c = 0xFFFFFF;
        s->u.color = -1;
        s->priority = 0;
        s->enabled = 1;
        s->flags |= g_SurfaceHidden;
        ((O *)eventRes)->count++;
    }
}

void EventRes_AddTexture(EventRes *eventRes, unsigned int param_2, unsigned int param_3)
{
    unsigned int uVar1;
    int iVar2;
    int iVar3;
    int iVar4;

    if (*(int *)(((int)eventRes) + 0x2cd8) < 0xf) {
        iVar4 = 0;
        iVar3 = 0;
        iVar2 = (int)eventRes;
        do {
            iVar3 = iVar3 + 1;
            if (*(int *)(iVar2 + 0x20bc) < 0)
                break;
            iVar4 = iVar4 + 1;
            iVar2 = iVar2 + 8;
        } while (iVar3 < 0xf);
        uVar1 = BustTex_FindIdByPath((const char *)param_2);
        iVar2 = ((int)eventRes) + iVar4 * 8;
        *(unsigned int *)(iVar2 + 0x20bc) = uVar1;
        *(unsigned int *)(iVar2 + 0x20c0) = param_3;
        TexBank_Load((char *)param_2, uVar1, 0);
        *(int *)(((int)eventRes) + 0x2cd8) = *(int *)(((int)eventRes) + 0x2cd8) + 1;
    }
    return;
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
                if (!Sound_LoadBank((Sound *)g_Sound, b))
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

void EventRes_AddCamBank(EventRes *eventRes, int param_2, unsigned int param_3)
{
    void *pvVar1;
    int iVar2;
    int iVar3;
    if ((*((int *)(((int)eventRes) + 0x2cec))) < 10) {
        iVar2 = 0;
        iVar3 = (int)eventRes;
        do {
            iVar2 = iVar2 + 1;
            if ((*((int *)(iVar3 + 0x2b40))) == 0) {
                pvVar1 = (void *)CamBank_Load(param_2);
                *((void **)(iVar3 + 0x2b40)) = pvVar1;
                if (pvVar1 == (void *)0x0) {
                    return;
                }
                iVar2 = *((int *)(((int)eventRes) + 0x2cec));
                *((unsigned int *)(iVar3 + 0x2b44)) = param_3;
                *((int *)(((int)eventRes) + 0x2cec)) = iVar2 + 1;
                if ((param_2 && param_2) && param_2) {
                }
                return;
            }
            iVar3 = iVar3 + 8;
        } while (iVar2 < 10);
    }
    return;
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
    sprintf(entry->name, D_089BD720, name);
    entry->deferred = type;
    entry->id = value;
}

extern int EventRes_IsCharaId(EventRes *eventRes, int x)
{
    int r = 0;
    int new_var;
    new_var = x;
    if ((new_var >= 0) && (new_var < 0x61)) {
        r = 1;
    }
    return r;
}

void EventRes_AddActor(EventRes *eventRes, int kind, int a2, int a3)
{
    int val;
    int id;
    int i;
    if (eventRes->actorCount >= 10)
        return;
    switch (kind) {
    case 0x98:
        val = Var_Get(VAR_SAKURA_COSTUME);
        break;
    case 0:
    case 1:
        val = g_Save.playerOutfit = Var_Get(VAR_PLAYER_OUTFIT);
        break;
    case 17:
    case 18:
    case 19:
    case 20:
        val = g_Save.servantCostume = Var_Get(VAR_SERVANT_COSTUME);
        break;
    case 2:
        val = Var_Get(VAR_RIN_COSTUME);
        break;
    case 3:
        val = Var_Get(VAR_RANI_COSTUME);
        break;
    case 4:
        val = Var_Get(VAR_SHINJI_COSTUME);
        break;
    case 11:
        val = Var_Get(VAR_LEO_COSTUME);
        break;
    default:
        val = -1;
        break;
    }
    id = eventRes->actorCount + 100;
    for (i = 0; i < 10; i++) {
        if (eventRes->actors[i].handle < 0) {
            eventRes->actors[i].handle = kind;
            eventRes->actors[i].id = a3;
            break;
        }
    }
    CharaPack_Spawn(1, id, kind, 4, -1, CharaParam_FindIndex(kind), 1, 0, 1, 0, val, a2, -1, 0, 0, 1, 0, 0, 1);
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

int EventRes_HasPakId(EventRes *eventRes, int v)
{
    R *s = (R *)eventRes;
    for (int i = 0; i < 15; i++) {
        if (s->a[i].k == v)
            return 1;
        if (s->b[i].k == v)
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
        int k, v;
        if (!strlen(eventRes->files2[i].name))
            continue;
        k = EventRes_GetServantPakGroup(eventRes, eventRes->files2[i].id);
        if (k == -1)
            continue;
        EventRes_ReleaseById(eventRes, eventRes->files2[i].id, 0);
        EventRes_ReleasePakById(eventRes, eventRes->files2[i].id);
        v = EventRes_GetServantPakId(eventRes, arg, k);
        if (k < 6 || k >= 9)
            continue;
        if (g_Save.chosenServantId == CHARA_SABER)
            sprintf(buf, D_089BD724, k, arg);
        else if (g_Save.chosenServantId == CHARA_ARCHER)
            sprintf(buf, D_089BD738, k, arg);
        else if (g_Save.chosenServantId == CHARA_CASTER)
            sprintf(buf, D_089BD74C, k, arg);
        else
            sprintf(buf, D_089BD760, k, arg);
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
        int ch = g_Save.chosenServantId;
        if (ch == 0x11) {
            if (n == 6)
                r = base + 25;
            else if (n == 7)
                r = base + 30;
            else if (n == 8)
                r = base + 35;
        } else if (ch == 0x12) {
            if (n == 6)
                r = base + 40;
            else if (n == 7)
                r = base + 45;
            else if (n == 8)
                r = base + 50;
        } else if (ch == 0x13) {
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
    int n = res->motionStartCount;
    if (n < 15) {
        res->motionStarts[n].actorId = actorId;
        res->motionStarts[n].slot = slot;
        res->motionStarts[n].motionId = motionId;
        res->motionStarts[n].loop = loop;
        res->motionStartCount = n + 1;
    }
}

struct A {
    char p0[0x14];
    int id;
    char p18[0x3D8];
    char s3F0[0x80];
    Motion *motion;
    char p474[0xC1];
    unsigned char b535;
    char p536[0x3A6];
    MotionSet *motionSet;
};

inline int Mid(A *a)
{
    if (a->motion)
        return a->motion->id;
    return -1;
}

inline void Del(Task *&p)
{
    if (p) {
        delete p;
        p = 0;
    }
}

inline void Del2(Task *p)
{
    if (p)
        delete p;
}

void EventRes_ReleaseAll(EventRes *eventRes, unsigned char ev)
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
                Sound_FreeBank((Sound *)g_Sound, eventRes->soundBanks[i].handle);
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
            int n = eventRes->motions[i].actorId;
            if (n >= 0) {
                A *a = (A *)Actor_FindById(n);
                if (a && CharaData_Find(a->id)) {
                    int k = eventRes->motions[i].slot;
                    if (ev) {
                        for (int j = 0; j < ((MotionPak *)a->motionSet->paks[k])->count; j++) {
                            if (Mid(a) == ((Motion *)((MotionPak *)a->motionSet->paks[k])->motions)[j].id) {
                                EventRes_AddMotionStart(eventRes, a->id, k, Mid(a), a->b535 != 0);
                                Model_RemoveMotion((Model *)a->s3F0, a->motion);
                            }
                        }
                    }
                    MotionPak_Release((MotionPak *)a->motionSet->paks[k]);
                    a->motionSet->paks[k] = 0;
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
            if (((Task *)eventRes->models[i].model)) {
                if (((Task *)eventRes->models[i].model))
                    delete ((Task *)eventRes->models[i].model);
                eventRes->models[i].model = (void *)0;
                eventRes->models[i].f0 = -1;
            }
        }
        eventRes->modelCount = 0;
    }
    if (eventRes->actorCount > 0) {
        for (int i = 0; i < 7; i++) {
            if (eventRes->actors[i].handle >= 0) {
                A *a = (A *)Actor_FindById(eventRes->actors[i].handle);
                if (a)
                    Chara_ReleaseResources((Actor *)a, 1);
                void *d = CharaData_Find(eventRes->actors[i].handle);
                if (d)
                    CharaData_Free((CharacterData *)d);
                CharaPack_ReleaseByCharaId(eventRes->actors[i].handle);
                eventRes->actors[i].handle = -1;
            }
        }
        eventRes->actorCount = 0;
    }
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

void EventRes_ReleaseById(EventRes *eventRes, int id, unsigned char ev)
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
                Sound_FreeBank((Sound *)g_Sound, eventRes->soundBanks[i].handle);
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
            int n = eventRes->motions[i].actorId;
            if (n >= 0 && eventRes->motions[i].id == id) {
                A *a = (A *)Actor_FindById(n);
                if (a && CharaData_Find(a->id)) {
                    int k = eventRes->motions[i].slot;
                    if (ev) {
                        for (int j = 0; j < ((MotionPak *)a->motionSet->paks[k])->count; j++) {
                            if (Mid(a) == ((Motion *)((MotionPak *)a->motionSet->paks[k])->motions)[j].id) {
                                EventRes_AddMotionStart(eventRes, a->id, k, Mid(a), a->b535 != 0);
                                Model_RemoveMotion((Model *)a->s3F0, a->motion);
                            }
                        }
                    }
                    MotionPak_Release((MotionPak *)a->motionSet->paks[k]);
                    a->motionSet->paks[k] = 0;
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
            if (((Task *)eventRes->models[i].model) && eventRes->models[i].id == id) {
                if (((Task *)eventRes->models[i].model))
                    delete ((Task *)eventRes->models[i].model);
                eventRes->models[i].model = (void *)0;
                eventRes->models[i].f0 = -1;
                eventRes->modelCount--;
            }
        }
    }
    if (eventRes->actorCount > 0) {
        for (int i = 0; i < 7; i++) {
            if (eventRes->actors[i].handle >= 0 && eventRes->actors[i].id == id) {
                A *a = (A *)Actor_FindById(eventRes->actors[i].handle);
                if (a)
                    Chara_ReleaseResources((Actor *)a, 1);
                void *d = CharaData_Find(eventRes->actors[i].handle);
                if (d)
                    CharaData_Free((CharacterData *)d);
                CharaPack_ReleaseByCharaId(eventRes->actors[i].handle);
                eventRes->actors[i].handle = -1;
                eventRes->actorCount--;
            }
        }
    }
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
