#ifndef GAME_LOGO_FUNCS_H
#define GAME_LOGO_FUNCS_H

typedef struct Logo Logo;
typedef struct Slideshow Slideshow;

#ifdef __cplusplus
extern "C" {
#endif
void Logo_Close(void);
void Logo_Draw(Logo *logo);
void Logo_Dtor(Logo *logo, int f);
int Logo_IsDone(void);
int Logo_IsSkipPressed(void);
void Logo_LoadAssets(void);
void Logo_StartFade(Logo *logo, int p1, int p2, int p3);
Logo *Logo_Update(Logo *logo);
void Logo_UpdateTask(Slideshow *show);
#ifdef __cplusplus
}
#endif

#endif
