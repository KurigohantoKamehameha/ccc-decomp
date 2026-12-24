#ifndef GAME_GALLERY_FUNCS_H
#define GAME_GALLERY_FUNCS_H

struct Gallery;
struct GalleryPart;
struct GalleryScreen;
struct GalleryScreenParams;
struct MethodPtr;
struct ScreenState;
struct ScreenStateRef;
struct Sequence;
struct State;

extern "C" {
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
bool Gallery_Open(void);
int Gallery_ReleasePack(GalleryScreen *screen);
void Gallery_SetPage(GalleryScreen *gallery, int page);
void Gallery_SetParam(Sequence *state, const GalleryScreenParams *galleryScreenParams);
void Gallery_SetPhase(ScreenState *screenState, int x);
void Gallery_SetStateRef(ScreenStateRef *screenStateRef, const MethodPtr *methodPtr, bool force);
int Gallery_StateRefEquals(void *arg0, const MethodPtr *methodPtr);
void Gallery_StaticInit(void);
void Gallery_Unload(int arg0);
void Gallery_Update(GalleryScreen *screen);
void Gallery_UpdateClose(GalleryScreen *screen);
void Gallery_UpdateMovie(Gallery *gallery);
void Gallery_UpdateNextPage(Gallery *gallery);
void Gallery_UpdateOpen(State *gallery);
void Gallery_UpdatePrevPage(Gallery *gallery);
void Gallery_UpdateView(void *s);
}

#endif
