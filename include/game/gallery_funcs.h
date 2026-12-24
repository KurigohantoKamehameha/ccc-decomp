#ifndef GAME_GALLERY_FUNCS_H
#define GAME_GALLERY_FUNCS_H

typedef struct Gallery Gallery;
typedef struct GalleryPart GalleryPart;
typedef struct GalleryScreen GalleryScreen;
typedef struct GallerySequence GallerySequence;
typedef struct MethodPtr MethodPtr;
typedef struct ScreenState ScreenState;
typedef struct ScreenStateRef ScreenStateRef;

#ifdef __cplusplus
extern "C" {
#endif
void Gallery_CallState(const void *f, GalleryScreen *galleryScreen);
unsigned int Gallery_CheckEntryFlags(unsigned int param_1, int param_2);
void Gallery_Close(void);
void Gallery_Draw(GalleryScreen *screen);
void Gallery_Dtor(GalleryScreen *screen, int f);
void Gallery_Finish(GalleryScreen *screen);
int Gallery_GetEntry(int a, unsigned int kind, int idx);
int Gallery_GetEntryMovie(int arg0, int arg1, int arg2);
int Gallery_GetEntryPath(int p0, int arg1, int arg2);
int Gallery_GetPageTable(GalleryScreen *galleryScreen, int kind, GalleryPart **list, int *count);
int Gallery_IsDone(void);
unsigned int Gallery_IsEntryAlwaysShown(GalleryScreen *galleryScreen, int arg1, int arg2);
int Gallery_IsEntryUnlocked(GalleryScreen *galleryScreen, int b, int idx, int d);
void Gallery_LoadPack(GalleryScreen *screen);
int Gallery_ReleasePack(GalleryScreen *screen);
void Gallery_SetPage(GalleryScreen *gallery, int page);
void Gallery_SetPhase(ScreenState *screenState, int x);
int Gallery_StateRefEquals(void *arg0, const MethodPtr *methodPtr);
void Gallery_StaticInit(void);
void Gallery_Unload(int arg0);
void Gallery_Update(GalleryScreen *screen);
void Gallery_UpdateClose(GalleryScreen *screen);
void Gallery_UpdateMovie(Gallery *gallery);
void Gallery_UpdateNextPage(Gallery *gallery);
void Gallery_UpdatePrevPage(Gallery *gallery);
void Gallery_UpdateSelect(Gallery *gallery);
void Gallery_UpdateView(void *s);
#ifdef __cplusplus
bool Gallery_IsState(void *s, MethodPtr v);
bool Gallery_Open(void);
void Gallery_SetState(GallerySequence *gallerySequence, MethodPtr v, bool b);
void Gallery_SetStateRef(ScreenStateRef *screenStateRef, const MethodPtr *methodPtr, bool force);
}
#endif

#endif
