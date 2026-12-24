#ifndef GAME_LAYOUT_SET_FUNCS_H
#define GAME_LAYOUT_SET_FUNCS_H

typedef struct Layout Layout;

#ifdef __cplusplus
extern "C" {
#endif
Layout *LayoutSet_Ctor(Layout *set);
void LayoutSet_Dtor(int p0, int p1);
void LayoutSet_Release(Layout *set);
void LayoutSet_SetPriority(Layout *widgets, int priority);
#ifdef __cplusplus
}
#endif

#endif
