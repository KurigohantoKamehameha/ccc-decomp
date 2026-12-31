#ifndef GAME_EVENT_RES_FUNCS_H
#define GAME_EVENT_RES_FUNCS_H

#include "game/addr.h"

typedef struct Actor Actor;
typedef struct EventEffectFile EventEffectFile;
typedef struct EventFile EventFile;
typedef struct EventHandle EventHandle;
typedef struct EventLoadList EventLoadList;
typedef struct EventModelEntry EventModelEntry;
typedef struct EventMotionStart EventMotionStart;
typedef struct EventPicture EventPicture;
typedef struct EventRes EventRes;

#ifdef __cplusplus
extern "C" {
#endif
void EventRes_AddActor(EventRes *eventRes, int kind, int variant, int ownerId);
void EventRes_AddCamBank(EventRes *eventRes, Addr path, int id);
void EventRes_AddEffectFile(EventRes *eventRes, char *name, int id);
void EventRes_AddModel(EventRes *eventRes, Addr a, int b);
int EventRes_AddMotion(EventRes *eventRes, const char *name, int arg);
void EventRes_AddMotionStart(EventRes *res, int actorId, int slot, int motionId, unsigned char loop);
void EventRes_AddPak(EventRes *eventRes, EventLoadList *eventLoadList, int id);
void EventRes_AddPicture(EventRes *eventRes, char *path, int id);
void EventRes_AddSoundBank(EventRes *eventRes, Addr id, int tag);
void EventRes_AddTexture(EventRes *eventRes, const char *path, int id);
void EventRes_AttachMotions(EventRes *eventRes, Actor *a);
void EventRes_ClearMotionStarts(EventRes *eventRes);
Addr EventRes_ClearName(EventRes *eventRes, EventFile *eventFile);
Addr EventRes_CopyName(EventRes *eventRes, EventFile *dest, EventFile *source);
EventRes *EventRes_Ctor(EventRes *eventRes);
void EventRes_DisableActors(EventRes *eventRes);
void EventRes_Dtor(EventRes *eventRes, int flags);
EventHandle *EventRes_GetCamBank(EventRes *res, int index);
int EventRes_GetCount(EventRes *eventRes, unsigned int kind);
EventEffectFile *EventRes_GetEffectFile(EventRes *res, int index);
EventModelEntry *EventRes_GetModel(EventRes *res, int index);
EventMotionStart *EventRes_GetMotionStart(EventRes *res, int index);
int EventRes_GetMotionStartCount(EventRes *eventRes);
EventPicture *EventRes_GetPicture(EventRes *res, int index);
int EventRes_GetServantPakGroup(EventRes *eventRes, int pakId);
int EventRes_GetServantPakId(EventRes *unused, int costume, int group);
int EventRes_GetServantPakIndex(void *unused, int pakId);
int EventRes_HasPakId(EventRes *eventRes, int pakId);
int EventRes_IsCharaId(EventRes *eventRes, int id);
void EventRes_LoadPendingMotions(EventRes *eventRes);
int EventRes_RefreshCharaPaks(EventRes *eventRes, int costume);
void EventRes_ReleaseActors(EventRes *res);
void EventRes_ReleaseAll(EventRes *eventRes, unsigned char keepsMotion);
void EventRes_ReleaseAllPaks(EventRes *eventRes);
void EventRes_ReleaseAllTrap(void);
void EventRes_ReleaseById(EventRes *eventRes, int id, unsigned char keepsMotion);
void EventRes_ReleaseByIdTrap(void);
void EventRes_ReleasePakById(EventRes *eventRes, int id);
void EventRes_ReleasePaks(EventRes *eventRes);
void EventRes_ReleaseServantExPak(void *eventRes);
void EventRes_ReplacePak(EventRes *eventRes, const char *name);
void EventRes_RequestPak(EventRes *eventRes, const char *name, int value, unsigned char type, unsigned char load);
void EventRes_RequestPaks(EventRes *eventRes);
void EventRes_SetName(void *owner, EventFile *entry, const char *name, unsigned char type, int value);
#ifdef __cplusplus
}
#endif

#endif
