#ifndef GAME_TITLE_ADVICE_FUNCS_H
#define GAME_TITLE_ADVICE_FUNCS_H

struct TitleAdvice;

extern "C" {
void *TitleAdvice_Ctor(TitleAdvice *advice);
void TitleAdvice_Draw(TitleAdvice *advice);
void TitleAdvice_Dtor(TitleAdvice *advice, int f);
int TitleAdvice_IsOpen(void);
void TitleAdvice_Open(void);
void TitleAdvice_Start(TitleAdvice *advice);
void TitleAdvice_Update(TitleAdvice *advice);
}

#endif
