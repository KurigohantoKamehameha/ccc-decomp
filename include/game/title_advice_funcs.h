#ifndef GAME_TITLE_ADVICE_FUNCS_H
#define GAME_TITLE_ADVICE_FUNCS_H

typedef struct TitleAdvice TitleAdvice;

#ifdef __cplusplus
extern "C" {
#endif
void *TitleAdvice_Ctor(TitleAdvice *advice);
void TitleAdvice_Draw(TitleAdvice *advice);
void TitleAdvice_Dtor(TitleAdvice *advice, int flags);
int TitleAdvice_IsOpen(void);
void TitleAdvice_Open(void);
void TitleAdvice_Start(TitleAdvice *advice);
void TitleAdvice_Update(TitleAdvice *advice);
#ifdef __cplusplus
}
#endif

#endif
