#include "game/funcs.h"
#include "game/layout.h"
void Layout_PlayMotion(Layout *, int, unsigned char, unsigned char);

typedef struct {
    char pad[0x50];
    Layout layout;
    char padB0[0x140];
    char sequence[0x10];
    int step;
    char pad204[0x10];
    int selection;
} Menu;

extern const char SgDir_UpdateClose_method[1];
extern const char D_089B9FB4[1];
extern const char D_089B9FC4[1];
extern const char D_089B9FD4[1];
extern const char D_089B9FE4[1];
extern const char D_089B9FF0[1];
extern void Layout_Setup(Layout *, int, int, int, int, int);
extern void Layout_SetPartNamed(Layout *, const char *, int);
extern int Layout_IsMotionStop(Layout *);
extern void SgDir_SetPhase(void *, int);
extern void SgDir_SetState(void *, const char *, int);

void SgDir_UpdateOpen(Menu *menu)
{
    switch (menu->step) {
    case 0: {
        Layout *layout = &menu->layout;
        Layout_Setup(layout, 0x428, 0x428, 0x266, 1, 1);
        int initial = 0x134000C;
        Layout_SetPartNamed(layout, D_089B9FB4, initial);
        Layout_SetPartNamed(layout, D_089B9FC4, initial);
        Layout_SetPartNamed(layout, D_089B9FD4, initial);
        switch (menu->selection) {
        case 0:
            Layout_SetPartNamed(layout, D_089B9FE4, 0x2660001);
            Layout_SetPartNamed(layout, D_089B9FF0, 0x2660002);
            break;
        case 1:
            Layout_SetPartNamed(layout, D_089B9FE4, 0x2660002);
            Layout_SetPartNamed(layout, D_089B9FF0, 0x2660003);
            break;
        case 2:
            Layout_SetPartNamed(layout, D_089B9FE4, 0x2660003);
            Layout_SetPartNamed(layout, D_089B9FF0, 0x2660004);
            break;
        }
        Layout_PlayMotion(layout, 0, 1, 0);
        Se_Play(0x222);
        SgDir_SetPhase(menu->sequence, 1);
        break;
    }
    case 1:
        if (Layout_IsMotionStop(&menu->layout) == 1) {
            SgDir_SetState(menu->sequence, SgDir_UpdateClose_method, 0);
        }
        break;
    }
}
