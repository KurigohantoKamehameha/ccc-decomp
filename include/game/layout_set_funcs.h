#ifndef GAME_LAYOUT_SET_FUNCS_H
#define GAME_LAYOUT_SET_FUNCS_H

struct Layout;

extern "C" {
Layout *LayoutSet_Ctor(Layout *set);
void LayoutSet_Dtor(int p0, int p1);
void LayoutSet_Release(Layout *set);
void LayoutSet_SetPriority(Layout *widgets, int priority);
}

#endif
