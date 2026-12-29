#ifndef GAME_LAYOUT_SET_FUNCS_H
#define GAME_LAYOUT_SET_FUNCS_H

typedef struct Layout Layout;

#ifdef __cplusplus
extern "C" {
#endif
Layout *LayoutSet_Ctor(Layout *set);
void LayoutSet_Dtor(Layout *set, int flags);
void LayoutSet_Release(Layout *set);
void LayoutSet_SetPriority(Layout *set, int priority);
#ifdef __cplusplus
}
#endif

#endif
