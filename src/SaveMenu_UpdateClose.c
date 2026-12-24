#include "game/layout_funcs.h"
typedef struct {
    char pad[0x50];
    Layout layout;
    char padB0[0x60];
    char data[0x3C];
    char sequence[0x10];
    int step;
    char pad160[0x140];
    int mode;
} SaveMenu;
extern int Layout_IsMotionStop(Layout *);
extern void FadeRect_FadeOut(void *);
extern void SaveMenu_SetState(void *, const char *, int);
extern void SaveMenu_SetPhase(void *, int);
extern const char SaveMenu_Unload_method[1];

void SaveMenu_UpdateClose(SaveMenu *menu)
{
    switch (menu->step) {
    case 0:
        Layout_PlayMotion(&menu->layout, 3, 1, 0);
        if (menu->mode == 4) {
            FadeRect_FadeOut(menu->data);
        }
        SaveMenu_SetPhase(menu->sequence, 1);
        break;
    case 1:
        if (Layout_IsMotionStop(&menu->layout)) {
            SaveMenu_SetState(menu->sequence, SaveMenu_Unload_method, 0);
        }
        break;
    }
}
