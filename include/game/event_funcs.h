#ifndef GAME_EVENT_FUNCS_H
#define GAME_EVENT_FUNCS_H

#include "game/addr.h"

typedef struct Actor Actor;
typedef struct Event Event;
typedef struct EventPicture EventPicture;
typedef struct EventRes EventRes;
typedef struct Vec3W Vec3W;

#ifdef __cplusplus
extern "C" {
#endif
void Event_AddActor(Event *event, int id, int motion);
void Event_AddActorRestore(Event *event, int actorId, int level, int who);
void Event_AddHiddenActor(Event *event, Actor *actor);
int Event_AreModelsDone(Event *event);
void Event_AttachMotions(Event *s, Actor *actor);
void Event_ClearBusy(Event *s);
void Event_ClearCurrentBusy(void);
void Event_Close(void);
void Event_CloseCurrent(void);
void *Event_Ctor(void *event, int a);
void Event_DisableActors(Event *s);
void Event_Draw(Event *event);
void Event_DrawPictures(Event *o);
void Event_Dtor(Event *event, int flag);
EventPicture *Event_FindPicture(Event *event, int id);
void Event_RequestOutfitPak(Event *e, int kind);
Addr Event_Get(void);
int Event_HasEffectFile(Event *o, int id);
void Event_HideActors(Event *event);
void Event_HidePicture(Event *e, int id);
unsigned char Event_IsActive(void);
int Event_IsCurrentNotLoading(void);
int Event_IsNotLoading(Event *event);
int Event_IsPakReady(Event *event);
void Event_LoadFiles(EventRes *eventRes);
void Event_LoadFiles2(EventRes *eventRes);
void Event_LoadFilesById(EventRes *eventRes, int id);
int Event_LoadMapTextures(Event *event);
void Event_LoadPak(Event *e, int *name);
void Event_Open(int scriptOffset);
void Event_PlayCamera(Event *o, int index);
void Event_PlayCameraAt(Event *o, int index, Vec3W *pos, float yaw);
void Event_PlayModels(Event *event);
void Event_PrepareScript(Event *o);
void Event_RefreshCurrentPaks(int costume);
int Event_RefreshPaks(Event *event, int kind);
void Event_ReleaseModels(Event *event);
void Event_ReleaseRes(Event *event);
void Event_ReloadServant(Event *o, int kind);
void Event_ReloadServantEx(Event *o, int costume);
void Event_RequestCharaPak(Event *a0, int scene, unsigned char replaces, int costumeArg, unsigned char isAsync);
void Event_RequestPlayerPak(Event *o, int version);
void Event_RequestSakuraPak(Event *e, int kind);
void Event_RequestServantExPak(Event *o, int costume);
void Event_RequestServantPak(Event *o, int version);
void Event_RestoreActors(Event *event);
void Event_SetActive(int active);
void Event_SetBusy(Event *s);
void Event_SetCurrentBusy(void);
void Event_SetKeepActorsVisible(Event *s, unsigned char isVisible);
void Event_SetPictureNegatePriority(Event *event, int id);
void Event_SetReplaceNextPak(Event *s);
void Event_Setup(int id);
void Event_ShowActors(int *event);
void Event_ShowPicture(Event *e, int id);
void Event_StartLoad(Event *event);
void Event_StartMotions(Event *x);
void Event_Update(Event *s);
#ifdef __cplusplus
}
#endif

#endif
