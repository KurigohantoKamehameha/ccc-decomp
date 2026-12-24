#include "game/layout.h"
#include "game/popup_dialog.h"
#include "game/save.h"
struct SvtSelect;

struct PopupDialogView : PopupDialog {
    int Se() const { return choice == 0 ? (yesSound >= 0 ? yesSound : 3) : (noSound >= 0 ? noSound : 3); }
};

extern "C" {
void Layout_PlayMotion(void *, int, int, int);
int Layout_IsMotionStopAt(void *, int);
bool MenuInput_IsUpDownPressed(void);
bool MenuInput_IsCrossPressed(int);
bool MenuInput_IsCirclePressed(int);
void Se_Play(int);
int Layout_IsMotionStop(void *);
void MenuIndicator_Release(void *);
void Layout_Release(void *);
void PopupDialog_PositionIcons(PopupDialogView *);
void Layout_Update(void *);
void MenuIndicator_Update(void *);
}

inline int Pressed(int n)
{
    int r = MenuInput_IsCirclePressed(n);
    return r;
}

extern "C" void PopupDialog_Update(SvtSelect *svtSelect)
{
    PopupDialogView *view = (PopupDialogView *)svtSelect;
    if (view->mode != -1) {
        switch (view->state) {
        case 1:
            if (!view->motionStarted) {
                switch (view->mode) {
                case 0:
                case 1:
                case 2:
                    Layout_PlayMotion(&view->layout, 0, 1, 0);
                    view->motionStarted = true;
                    break;
                case 3:
                case 4:
                    Layout_PlayMotion(&view->layout, 1, 1, 0);
                    view->motionStarted = true;
                    break;
                case 5:
                case 6:
                    Layout_PlayMotion(&view->layout, 2, 1, 0);
                    view->motionStarted = true;
                    break;
                }
            } else {
                switch (view->mode) {
                case 0:
                case 1:
                case 2:
                    if (Layout_IsMotionStopAt(&view->layout, 0) == 1)
                        view->state = 2;
                    break;
                case 3:
                case 4:
                    if (Layout_IsMotionStopAt(&view->layout, 1) == 1)
                        view->state = 2;
                    break;
                case 5:
                case 6:
                    if (Layout_IsMotionStopAt(&view->layout, 2) == 1)
                        view->state = 2;
                    break;
                }
                view->fade += 0.25f;
                if (!(view->fade < 1.0f))
                    view->fade = 1.0f;
            }
            break;
        case 2:
            if (view->mode == 3 || view->mode == 4 || view->mode == 5 || view->mode == 6) {
                if (MenuInput_IsUpDownPressed())
                    view->choice = view->choice == 0;
                else if (MenuInput_IsCrossPressed(1))
                    view->choice = 1;
            }
            if (view->mode != 0) {
                int hit;
                if (view->mode == 3 || view->mode == 4 || view->mode == 5 || view->mode == 6)
                    hit = Pressed(-1);
                else
                    hit = MenuInput_IsCirclePressed(-1);
                if (hit) {
                    if (view->mode == 3 || view->mode == 4 || view->mode == 5 || view->mode == 6)
                        Se_Play(view->Se());
                    else
                        Se_Play(3);
                    view->motionStarted = false;
                    view->state = 3;
                }
            }
            break;
        case 3:
            view->fade -= 0.25f;
            if (view->fade <= 0.05f)
                view->fade = 0.0f;
            if (!view->motionStarted) {
                switch (view->mode) {
                case 0:
                case 1:
                case 2:
                    Layout_PlayMotion(&view->layout, 0, 1, 1);
                    break;
                case 3:
                case 4:
                    Layout_PlayMotion(&view->layout, 1, 1, 1);
                    break;
                case 5:
                case 6:
                    Layout_PlayMotion(&view->layout, 2, 1, 1);
                    break;
                }
                view->motionStarted = true;
            } else if (Layout_IsMotionStop(&view->layout) == 1) {
                view->motionStarted = false;
                if (view->noPause == 0)
                    g_GameState.pauseMode = 0;
                for (int i = 5; i >= 0; i--)
                    view->messages[i] = 0;
                view->state = 0;
                MenuIndicator_Release(&view->indicator);
                Layout_Release(&view->layout);
            }
            break;
        }
        PopupDialog_PositionIcons(view);
        Layout_Update(&view->layout);
        MenuIndicator_Update(&view->indicator);
    }
}
