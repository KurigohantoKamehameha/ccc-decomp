#include "game/layout.h"
#include "game/popup_dialog.h"
struct PopupDialogView : PopupDialog {
    int Se() const { return choice == 0 ? (yesSound >= 0 ? yesSound : 3) : (noSound >= 0 ? noSound : 3); }
};



struct GameState { int f0, f4; };

extern "C" {
void Layout_PlayMotion(void *, int, int, int);
int Layout_IsMotionStopAt(void *, int);
bool MenuInput_IsUpDownPressed(void);
bool MenuInput_IsCrossPressed(int);
bool MenuInput_IsCirclePressed(int);
void Se_Play(int);
int Layout_IsMotionStop(void *);
extern GameState g_GameState;
void MenuIndicator_Release(void *);
void Layout_Release(void *);
void PopupDialog_PositionIcons(PopupDialogView *);
void Layout_Update(void *);
void MenuIndicator_Update(void *);
}
inline int Pressed(int n) { int r = MenuInput_IsCirclePressed(n); return r; }
extern "C" void PopupDialog_Update(PopupDialogView *s)
{
    if (s->mode != -1) {
        switch (s->state) {
        case 1:
            if (!s->motionStarted) {
                switch (s->mode) {
                case 0: case 1: case 2: Layout_PlayMotion(((char *)&s->layout), 0, 1, 0); s->motionStarted = true; break;
                case 3: case 4: Layout_PlayMotion(((char *)&s->layout), 1, 1, 0); s->motionStarted = true; break;
                case 5: case 6: Layout_PlayMotion(((char *)&s->layout), 2, 1, 0); s->motionStarted = true; break;
                }
            } else {
                switch (s->mode) {
                case 0: case 1: case 2: if (Layout_IsMotionStopAt(((char *)&s->layout), 0) == 1) s->state = 2; break;
                case 3: case 4: if (Layout_IsMotionStopAt(((char *)&s->layout), 1) == 1) s->state = 2; break;
                case 5: case 6: if (Layout_IsMotionStopAt(((char *)&s->layout), 2) == 1) s->state = 2; break;
                }
                s->fade += 0.25f;
                if (!(s->fade < 1.0f)) s->fade = 1.0f;
            }
            break;
        case 2:
            if (s->mode == 3 || s->mode == 4 || s->mode == 5 || s->mode == 6) {
                if (MenuInput_IsUpDownPressed()) s->choice = s->choice == 0;
                else if (MenuInput_IsCrossPressed(1)) s->choice = 1;
            }
            if (s->mode != 0) {
                int hit;
                if (s->mode == 3 || s->mode == 4 || s->mode == 5 || s->mode == 6) hit = Pressed(-1); else hit = MenuInput_IsCirclePressed(-1);
                if (hit) {
                    if (s->mode == 3 || s->mode == 4 || s->mode == 5 || s->mode == 6) Se_Play(s->Se()); else Se_Play(3);
                    s->motionStarted = false;
                    s->state = 3;
                }
            }
            break;
        case 3:
            s->fade -= 0.25f;
            if (s->fade <= 0.05f) s->fade = 0.0f;
            if (!s->motionStarted) {
                switch (s->mode) {
                case 0: case 1: case 2: Layout_PlayMotion(((char *)&s->layout), 0, 1, 1); break;
                case 3: case 4: Layout_PlayMotion(((char *)&s->layout), 1, 1, 1); break;
                case 5: case 6: Layout_PlayMotion(((char *)&s->layout), 2, 1, 1); break;
                }
                s->motionStarted = true;
            } else if (Layout_IsMotionStop(((char *)&s->layout)) == 1) {
                s->motionStarted = false;
                if (s->noPause == 0) g_GameState.f0 = 0;
                for (int i = 5; i >= 0; i--) s->messages[i] = 0;
                s->state = 0;
                MenuIndicator_Release(((char *)&s->indicator));
                Layout_Release(((char *)&s->layout));
            }
            break;
        }
        PopupDialog_PositionIcons(s);
        Layout_Update(((char *)&s->layout));
        MenuIndicator_Update(((char *)&s->indicator));
    }
}
