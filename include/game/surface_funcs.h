#ifndef GAME_SURFACE_FUNCS_H
#define GAME_SURFACE_FUNCS_H

typedef struct Surface Surface;

#ifdef __cplusplus
extern "C" {
#endif
void Surface_AddAlwaysFlag1(void);
Surface *Surface_Ctor(Surface *surface);
void Surface_Draw(Surface *surface);
void Surface_Dtor(Surface *surface, int flag);
void Surface_FlipPriority(Surface *surface, int arg1, int arg2);
void Surface_NegatePriority(Surface *surface);
void Surface_RestorePriority(Surface *surface);
void Surface_SetResource(Surface *surface, int id);
#ifdef __cplusplus
Surface *Surface_CtorWithImage(Surface *surface, struct Pos2W *pos, int id, int color, int priority, int enabled);
}
#endif

#endif
