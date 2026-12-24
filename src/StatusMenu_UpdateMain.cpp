#include "game/layout.h"
#include "game/status_menu.h"
extern "C" {
extern const char StatusMenu_UpdateClose_method[1];
int MenuInput_IsCrossPressed(int);
int MenuInput_IsLPressed(int);
int MenuInput_IsRPressed(int);
int MenuInput_IsSquarePressed(int);
int MenuInput_IsLeftRightShoulderPressed(int);
int Layout_GetFrame(Layout *);
int Layout_IsMotionStop(Layout *);
void Layout_PlayMotion(Layout *, int, int, int);
void StatusMenu_SetPhase(void *, int);
void StatusMenu_SetState(void *, const char *, int);
void MenuInput_SelectUpDown(void *, int, int, int);
int Se_Play(int);

void StatusMenu_UpdateMain(StatusMenu *menu)
{
    switch (menu->state.phase) {
    case 0:
        if (MenuInput_IsCrossPressed(0)) {
            bool ok = 0;
            if (menu->page == 0)
                ok = 1;
            else if (menu->page == 1) {
                if (menu->skillsOpen == 1) {
                    menu->skillsOpen = 0;
                    Layout_PlayMotion(&menu->layout, 2, 0, 0);
                    StatusMenu_SetPhase(((char *)&menu->state), 1);
                } else
                    ok = 1;
            }
            if (ok == 1) {
                Se_Play(5);
                StatusMenu_SetState(((char *)&menu->state), StatusMenu_UpdateClose_method, 0);
            } else
                Se_Play(5);
        } else if (MenuInput_IsLPressed(0) || MenuInput_IsRPressed(0)) {
            if (menu->skillsOpen == 0) {
                if (menu->page == 0) {
                    Layout_PlayMotion(&menu->layout, 0, 0, 0);
                    menu->page = 1;
                } else if (menu->page == 1) {
                    Layout_PlayMotion(&menu->layout, 3, 0, 0);
                    menu->page = 0;
                }
                StatusMenu_SetPhase(((char *)&menu->state), 1);
                Se_Play(0x2D);
            }
        } else if (MenuInput_IsSquarePressed(0)) {
            if (menu->page == 1) {
                bool ok = 0;
                if (menu->skillsOpen == 0) {
                    menu->skillsOpen = 1;
                    Layout_PlayMotion(&menu->layout, 1, 0, 0);
                    ok = 1;
                } else if (menu->skillsOpen == 1) {
                    menu->skillsOpen = 0;
                    Layout_PlayMotion(&menu->layout, 2, 0, 0);
                    ok = 1;
                }
                if (ok) {
                    StatusMenu_SetPhase(((char *)&menu->state), 1);
                    Se_Play(0xF);
                }
            }
        } else if (menu->page == 1 && menu->skillsOpen == 1) {
            if (MenuInput_IsLeftRightShoulderPressed(0)) {
                if (((int *)&menu->row)[0] < 5) {
                    Se_Play(2);
                    menu->column = menu->column == 0;
                }
            } else
                MenuInput_SelectUpDown(((int *)&menu->row), 5, 0, 1);
        }
        break;
    case 1:
        if (Layout_GetFrame(&menu->layout) == 10 && menu->page != menu->shownPage) {
            if (menu->shownPage == 0)
                menu->shownPage = 1;
            else if (menu->shownPage == 1)
                menu->shownPage = 0;
        }
        if (Layout_IsMotionStop(&menu->layout))
            StatusMenu_SetPhase(((char *)&menu->state), 0);
        break;
    }
}
}
