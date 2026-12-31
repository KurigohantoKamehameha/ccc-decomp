#ifndef GAME_GALLERY_FUNCS_H
#define GAME_GALLERY_FUNCS_H

#include "game/ref.h"
#include "game/addr.h"
#include "game/bool.h"
#include "game/screen_state.h"

typedef struct Gallery Gallery;
typedef struct GalleryPart GalleryPart;
typedef struct GalleryScreen GalleryScreen;
typedef struct GalleryScreenParams GalleryScreenParams;

#ifdef __cplusplus
extern "C" {
#endif
void Gallery_CallState(const void *state, GalleryScreen *galleryScreen);
unsigned int Gallery_CheckEntryFlags(UAddr unused, GalleryPart *entry);
void Gallery_Close(void);
Addr Gallery_Ctor(GalleryScreen *screen);
void Gallery_Draw(GalleryScreen *screen);
void Gallery_Dtor(GalleryScreen *screen, int flags);
void Gallery_Finish(GalleryScreen *screen);
Addr Gallery_GetEntry(Addr gallery, unsigned int kind, int index);
int Gallery_GetEntryMovie(Addr gallery, int kind, int index);
Addr Gallery_GetEntryPath(Addr gallery, int category, int index);
int Gallery_GetPageTable(GalleryScreen *galleryScreen, int kind, GalleryPart **list, int *count);
int Gallery_IsDone(void);
unsigned int Gallery_IsEntryAlwaysShown(GalleryScreen *gallery, int kind, int index);
int Gallery_IsEntryUnlocked(GalleryScreen *galleryScreen, int kind, int index);
void Gallery_LoadAssets(GalleryScreen *screen);
void Gallery_LoadPack(GalleryScreen *screen);
void Gallery_ReleasePack(GalleryScreen *screen);
void Gallery_SetPage(GalleryScreen *gallery, int page);
void Gallery_SetParam(ScreenState *state, const GalleryScreenParams *galleryScreenParams);
void Gallery_SetPhase(ScreenState *screenState, int phase);
void Gallery_StaticInit(void);
void Gallery_Unload(GalleryScreen *gallery);
void Gallery_Update(GalleryScreen *screen);
void Gallery_UpdateClose(GalleryScreen *screen);
void Gallery_UpdateMovie(Gallery *gallery);
void Gallery_UpdateNextPage(Gallery *gallery);
void Gallery_UpdateOpen(GalleryScreen *gallery);
void Gallery_UpdatePrevPage(Gallery *gallery);
void Gallery_UpdateSelect(GalleryScreen *gallery);
void Gallery_UpdateView(GalleryScreen *s);
#ifdef __cplusplus
bool Gallery_IsState(ScreenState *state, ScreenStateFunc method);
bool Gallery_Open(void);
void Gallery_SetState(ScreenState *state, ScreenStateFunc method, bool force);
void Gallery_SetStateRef(ScreenState *state, const ScreenStateFunc *method, bool force);
bool Gallery_StateRefEquals(const ScreenState *state, const ScreenStateFunc *method);
}
#endif

#endif
