#include "notice.h"

#include "../psp/kernel.h"
#include "../settings.h"
#include "overlay.h"
#include "update_notice.h"

#include <stdio.h>
#include <string.h>

#define SCREEN_WIDTH 480
#define TOP 6
#define HEIGHT 18
#define TEXT_SIZE 13
#define MARGIN 6
// In vertical blanks
#define SHOWN_TIME 90
#define TIME_PER_BYTE 4
#define COLOR_BOX 0xC0301C10
#define COLOR_TEXT 0xFFFFFFFF

static const char *const *s_Text;
static int s_Until;

void Notice_Show(const char *const text[LANGUAGE_COUNT])
{
    s_Text = text;
    if (!text)
        return;
    s_Until = Kernel_GetVblankCount() + SHOWN_TIME + (int)strlen(text[Language_Get()]) * TIME_PER_BYTE;
}

static void DrawBox(const char *text, int right)
{
    const int width = Overlay_GetTextWidth(TEXT_SIZE, text) + 2 * MARGIN;
    Overlay_Fill(right - width, TOP, width, HEIGHT, COLOR_BOX);
    Overlay_Text(right - width + MARGIN, TOP + 2, width, HEIGHT, TEXT_SIZE, COLOR_TEXT, text);
}

void Notice_Draw(void)
{
    const int isCounting = Settings_Get(SETTING_SHOWS_RATE);
    int right = SCREEN_WIDTH - MARGIN;
    char text[16];
    UpdateNotice_Answer();
    if (s_Text && Kernel_GetVblankCount() > s_Until)
        s_Text = 0;
    if (!s_Text && !isCounting)
        return;
    Overlay_Begin();
    Overlay_Place(LABEL_RIGHT);
    if (isCounting) {
        snprintf(text, sizeof(text), "%3d", Kernel_GetPictureRate());
        DrawBox(text, right);
        right -= Overlay_GetTextWidth(TEXT_SIZE, text) + 3 * MARGIN;
    }
    if (s_Text) {
        Overlay_Place(LABEL_RIGHT);
        DrawBox(s_Text[Language_Get()], right);
    }
    Overlay_End();
}
