#ifndef GAME_SURFACE_FUNCS_H
#define GAME_SURFACE_FUNCS_H

struct Surface;

extern "C" {
void Surface_AddAlwaysFlag1(void);
Surface *Surface_Ctor(Surface *surface);
void Surface_Draw(Surface *surface);
void Surface_Dtor(Surface *surface, int f);
void Surface_FlipPriority(Surface *surface, int arg1, int arg2);
void Surface_NegatePriority(Surface *surface);
void Surface_RestorePriority(Surface *surface);
void Surface_SetResource(Surface *, int);
}

#endif
