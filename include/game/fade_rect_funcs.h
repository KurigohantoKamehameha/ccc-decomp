#ifndef GAME_FADE_RECT_FUNCS_H
#define GAME_FADE_RECT_FUNCS_H

typedef struct FadeRect FadeRect;
typedef struct Rect Rect;

#ifdef __cplusplus
extern "C" {
#endif
FadeRect *FadeRect_Ctor(FadeRect *rect, int baseColor, int duration, int layer, int priority);
void FadeRect_Draw(FadeRect *rect);
void FadeRect_Dtor(void *p, int flag);
void FadeRect_FadeIn(FadeRect *rect);
void FadeRect_FadeOut(FadeRect *rect);
void FadeRect_SetDuration(FadeRect *rect, int layer);
void FadeRect_SetRect(void *fadeArg, const Rect *rect);
void FadeRect_Update(Rect *rect);
#ifdef __cplusplus
}
#endif

#endif
