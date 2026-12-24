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
extern const char s_shar_32x32_01_4[1];
extern const char s_shar_32x32_02_3[1];
extern const char s_shar_32x32_03_2[1];
extern const char s_sg_lv_00[1];
extern const char s_sg_lv_01[1];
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
        Layout_SetPartNamed(layout, s_shar_32x32_01_4, initial);
        Layout_SetPartNamed(layout, s_shar_32x32_02_3, initial);
        Layout_SetPartNamed(layout, s_shar_32x32_03_2, initial);
        switch (menu->selection) {
        case 0:
            Layout_SetPartNamed(layout, s_sg_lv_00, 0x2660001);
            Layout_SetPartNamed(layout, s_sg_lv_01, 0x2660002);
            break;
        case 1:
            Layout_SetPartNamed(layout, s_sg_lv_00, 0x2660002);
            Layout_SetPartNamed(layout, s_sg_lv_01, 0x2660003);
            break;
        case 2:
            Layout_SetPartNamed(layout, s_sg_lv_00, 0x2660003);
            Layout_SetPartNamed(layout, s_sg_lv_01, 0x2660004);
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
