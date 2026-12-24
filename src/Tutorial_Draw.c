#include "game/tutorial.h"

extern void Gfx_DrawSprite(float x, float y, float scaleX, float scaleY, float rotation,
                         unsigned int color, void *, void *, int id, void *, int);
extern void BattleHud_FillRect(int color, int, void *, int, float x, float y, float width, float height);

void Tutorial_Draw(Tutorial *state)
{
    int stage = state->state;
    if (stage != 7) {
        int low = stage < 3;
        int mode = state->fadeMode;
        int overlay = 2;

        if (!low && stage < 6) {
            int asset = state->page;
            int drawMode = mode;
            int id = asset | 0x13A0000;
            int color = state->fadeColor;
            unsigned char alpha = color >> 24;
            unsigned int opacity = alpha & 0xFF;
            if (overlay == drawMode) {
                opacity = 255;
            }
            Gfx_DrawSprite(240.0f, 136.0f, 1.0f, 1.0f, 0.0f,
                          (opacity << 24) | 0xFFFFFFu, 0, 0, id, 0, 15);
            mode = state->fadeMode;
        }
        if (mode == overlay) {
            BattleHud_FillRect(state->fadeColor, -1, 0, 15, 0.0f, 0.0f, 480.0f, 272.0f);
        }
    }
}
