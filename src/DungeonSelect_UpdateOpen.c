#include "game/layout.h"
typedef struct {
    char pad[0x50];
    Layout layout;
    Layout layout2;
    char sequence[0x10];
    int step;
    char pad124[0x19C];
    char data[0x4C];
    int f30C;
} Menu;
extern int Layout_IsMotionStop(Layout *);
extern void func_088B6D98(Layout *);
extern void func_088BAA7C(void *);
extern void DungeonSelect_SetState(void *, const char *, int);
extern void DungeonSelect_SetPhase(void *, int);
extern const char D_089BC788[1];

void DungeonSelect_UpdateOpen(Menu *menu)
{
    switch (menu->step) {
    case 0:
        Layout_PlayMotion(&menu->layout, 2, 0, 0);
        func_088B6D98(&menu->layout);
        if (menu->f30C >= 0)
            Layout_PlayMotion(&menu->layout2, 6, 0, 0);
        else
            Layout_PlayMotion(&menu->layout2, 7, 0, 0);
        func_088BAA7C(menu->data);
        DungeonSelect_SetPhase(menu->sequence, 1);
        break;
    case 1:
        if (Layout_IsMotionStop(&menu->layout) && Layout_IsMotionStop(&menu->layout2))
            DungeonSelect_SetState(menu->sequence, D_089BC788, 0);
        break;
    }
}
