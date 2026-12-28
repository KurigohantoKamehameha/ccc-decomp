#ifndef GAME_LOGO_FUNCS_H
#define GAME_LOGO_FUNCS_H

typedef struct Logo Logo;

#ifdef __cplusplus
extern "C" {
#endif
void Logo_Close(void);
void Logo_Draw(Logo *logo);
void Logo_Dtor(Logo *logo, int flag);
int Logo_IsDone(void);
int Logo_IsSkipPressed(void);
void Logo_LoadAssets(void);
void Logo_StartFade(Logo *logo, int fadeFrom, int fadeTo, int fadeLength);
Logo *Logo_Ctor(Logo *logo);
void Logo_UpdateTask(Logo *show);
#ifdef __cplusplus
}
#endif

#endif
