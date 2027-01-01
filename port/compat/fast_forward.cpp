#include "fast_forward.h"

#include "wide.h"

#include "game/battle_funcs.h"
#include "game/event_funcs.h"

#include "../language.h"
#include "../psp/kernel.h"

extern "C" {
#include "../dialog/overlay.h"
}

#define SCREEN_WIDTH 480
#define SCREEN_HEIGHT 272
// Pictures of the game until everything has slid in, or out again
#define SLIDE_TIME 6
#define PANEL_WIDTH 190
#define PANEL_TOP 12
// Narration begins at the top, so the panel is at the bottom there.
#define NARRATION_TOP 236
// Battles have the health of the enemy there, so a small one without a word is below that.
#define BATTLE_WIDTH 92
#define BATTLE_TOP 47
#define PANEL_HEIGHT 22
#define SLANT 14
#define ARROWS 3
#define ARROW_WIDTH 9
#define ARROW_STEP 13
#define ARROW_TIME 4
#define STREAKS 14
// The upper and the lower part of the screen that streaks fly through
#define STREAK_ZONE 46
#define BLOCKS 16
#define BLOCK_SIZE 5
#define TEXT_SIZE 14

// Red is in the lowest byte.
#define COLOR_GREEN 0xCBEF1F
#define COLOR_DARK 0x281C06
#define COLOR_YELLOW 0x71F7FF
#define COLOR_WHITE 0xFFFFFF

// In vertical blanks. Between two events of a scene there is none for a moment.
#define LONGEST_GAP 30

int FastForward_IsPossible(void)
{
    static int until;
    if (Event_Get() || Event_IsActive() || Battle_Get())
        until = Kernel_GetVblankCount() + LONGEST_GAP;
    return Kernel_GetVblankCount() < until;
}

static uint32_t Fade(uint32_t color, int alpha)
{
    return color | (uint32_t)alpha << 24;
}

// Always the same for the same number, but without a pattern
static int Mix(int number, int range)
{
    uint32_t value = (uint32_t)number * 2654435761u;
    value ^= value >> 15;
    value *= 2246822519u;
    return (int)((value ^ value >> 13) % (uint32_t)range);
}

static void DrawStreaks(int time, int shown)
{
    int i;
    for (i = 0; i < STREAKS; i++) {
        const int length = 60 + Mix(i, 90);
        const int speed = 14 + Mix(i + 50, 16);
        const int way = SCREEN_WIDTH + length;
        const int round = (time * speed + Mix(i + 100, way)) / way;
        const int x = (time * speed + Mix(i + 100, way)) % way - length;
        const int row = Mix(i + round * STREAKS, STREAK_ZONE);
        const int y = i % 2 ? row : SCREEN_HEIGHT - 1 - row;
        Overlay_Slope(x, y, length, 1 + i % 3 / 2, 0, Fade(COLOR_GREEN, 0), Fade(i % 4 ? COLOR_GREEN : COLOR_WHITE, 0x90 * shown / SLIDE_TIME));
    }
}

// Squares come and go around the panel, like those the game takes its pictures apart with.
static void DrawBlocks(int time, int left, int top)
{
    int i;
    for (i = 0; i < BLOCKS; i++) {
        const int age = time + Mix(i, 12);
        const int number = i + age / 12 * BLOCKS;
        const int x = left - 30 + Mix(number, 60) / BLOCK_SIZE * BLOCK_SIZE;
        const int y = top - 5 + Mix(number + 7, 35) / BLOCK_SIZE * BLOCK_SIZE;
        Overlay_Slope(x, y, BLOCK_SIZE - 1, BLOCK_SIZE - 1, 0, Fade(COLOR_GREEN, 0xB0 - age % 12 * 14), Fade(COLOR_GREEN, 0xB0 - age % 12 * 14));
    }
}

static void DrawArrows(int time, int left, int top)
{
    const int half = PANEL_HEIGHT / 2 - 4;
    int i;
    for (i = 0; i < ARROWS; i++) {
        const int age = (time / ARROW_TIME + ARROWS - i) % ARROWS;
        const uint32_t color = Fade(age ? COLOR_GREEN : COLOR_WHITE, 0xFF - age * 0x50);
        const int x = left + i * ARROW_STEP;
        Overlay_Slope(x, top + 4, ARROW_WIDTH / 2, half, half, color, color);
        Overlay_Slope(x + half, top + 4 + half, ARROW_WIDTH / 2, half, half, color, color);
    }
}

void FastForward_Draw(void)
{
    static const char *const texts[LANGUAGE_COUNT] = {"早送り", "FAST FORWARD", "快进"};
    static int shown, time, width, top;
    const int isOn = Kernel_GetSpeed() > 1;
    int left;
    if (isOn && shown < SLIDE_TIME)
        shown++;
    else if (!isOn && shown > 0)
        shown--;
    if (!shown) {
        time = 0;
        return;
    }
    if (isOn || !time) {
        width = Battle_Get() ? BATTLE_WIDTH : PANEL_WIDTH;
        top = Battle_Get() ? BATTLE_TOP : Wide_IsNarrating() ? NARRATION_TOP : PANEL_TOP;
    }
    time++;
    left = SCREEN_WIDTH - width * shown * (2 * SLIDE_TIME - shown) / (SLIDE_TIME * SLIDE_TIME);
    Overlay_Begin();
    Overlay_Place(LABEL_AROUND);
    DrawStreaks(time, shown);
    Overlay_Place(LABEL_EDGE);
    DrawBlocks(time, left, top);
    Overlay_Slope(left, top, width + SLANT, PANEL_HEIGHT, -SLANT, Fade(COLOR_DARK, 0xE8), Fade(COLOR_DARK, 0xC0));
    Overlay_Slope(left - 5, top + PANEL_HEIGHT + 2, width + SLANT, 2, -1, Fade(COLOR_GREEN, 0xFF), Fade(COLOR_GREEN, 0x40));
    Overlay_Slope(left - 9 + SLANT, top, 5, PANEL_HEIGHT, -SLANT, Fade(COLOR_GREEN, 0xFF), Fade(COLOR_GREEN, 0xFF));
    DrawArrows(time, left + 20, top);
    if (width == PANEL_WIDTH)
        Overlay_Text(left + 68, top + 4, width, PANEL_HEIGHT, TEXT_SIZE, Fade(COLOR_WHITE, 0xFF), texts[Language_Get()]);
    Overlay_Text(left + width - 22, top + 4, width, PANEL_HEIGHT, TEXT_SIZE, Fade(COLOR_YELLOW, 0xFF), "x4");
    Overlay_End();
}
