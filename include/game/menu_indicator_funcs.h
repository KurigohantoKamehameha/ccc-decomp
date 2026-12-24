#ifndef GAME_MENU_INDICATOR_FUNCS_H
#define GAME_MENU_INDICATOR_FUNCS_H

typedef struct Layout Layout;

#ifdef __cplusplus
extern "C" {
#endif
void MenuIndicator_Draw(Layout *layout);
void MenuIndicator_Init(Layout *indicator);
void MenuIndicator_Release(Layout *layout);
void MenuIndicator_Update(Layout *layout);
#ifdef __cplusplus
}
#endif

#endif
